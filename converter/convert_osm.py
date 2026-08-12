#!/usr/bin/env python3
"""Build compact offline map/navigation files for an ESP8266 + 240x320 TFT.

Input:
  An Overpass Turbo .osm XML file.

Outputs:
  map.bin     Simplified road polylines used for rendering.
  places.bin  Ten spread-out, random road locations with short display names.
  routes.bin  Precomputed directed routes and maneuver steps for every A->B pair.
  metadata.json

The ESP8266 never parses XML and never runs graph routing. It only renders the
selected precomputed route, which keeps RAM and CPU usage predictable.
"""

from __future__ import annotations

import argparse
import json
import math
import random
import re
import struct
import sys
import unicodedata
from dataclasses import dataclass
from pathlib import Path
from typing import Sequence

import networkx as nx
import osmnx as ox
from shapely.geometry import LineString

MAP_MAGIC = b"MP01"
PLACES_MAGIC = b"PL01"
ROUTES_MAGIC = b"RS01"
FORMAT_VERSION = 2
UINT16_MAX = 65535
PLACE_NAME_BYTES = 24

MANEUVER_START = 0
MANEUVER_STRAIGHT = 1
MANEUVER_LEFT = 2
MANEUVER_RIGHT = 3
MANEUVER_ARRIVE = 4
MANEUVER_UTURN = 5

# Lower classes are more important and remain visible farther zoomed out.
ROAD_CLASS = {
    "motorway": 0,
    "motorway_link": 0,
    "trunk": 0,
    "trunk_link": 0,
    "primary": 1,
    "primary_link": 1,
    "secondary": 2,
    "secondary_link": 2,
    "tertiary": 3,
    "tertiary_link": 3,
    "unclassified": 4,
    "residential": 4,
    "living_street": 5,
    "service": 5,
}


@dataclass(frozen=True)
class Place:
    node: int
    x: int
    y: int
    name: str


@dataclass(frozen=True)
class NavStep:
    point_index: int
    distance_from_previous_m: int
    turn_angle_deg: int
    maneuver: int


@dataclass(frozen=True)
class RouteRecord:
    source: int
    target: int
    points: list[tuple[int, int]]
    steps: list[NavStep]
    length_m: int


def parse_args() -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Convert an Overpass .osm file into an interactive ESP8266 navigation demo."
    )
    parser.add_argument("osm_file", type=Path, help="Input .osm XML file")
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=Path("../firmware/data"),
        help="PlatformIO data directory",
    )
    parser.add_argument("--seed", type=int, default=20260725)
    parser.add_argument("--place-count", type=int, default=10)
    parser.add_argument(
        "--place-min-separation-m",
        type=float,
        default=450.0,
        help="Preferred minimum spacing between generated locations",
    )
    parser.add_argument(
        "--simplify-m",
        type=float,
        default=4.0,
        help="Map polyline simplification tolerance in projected metres",
    )
    parser.add_argument(
        "--route-simplify-m",
        type=float,
        default=2.0,
        help="Route polyline simplification tolerance in projected metres",
    )
    parser.add_argument(
        "--max-leg-m",
        type=float,
        default=650.0,
        help="Insert a straight navigation checkpoint when a leg is longer than this",
    )
    parser.add_argument(
        "--turn-threshold-deg",
        type=float,
        default=28.0,
        help="Minimum direction change treated as a maneuver",
    )
    parser.add_argument(
        "--max-total-bytes",
        type=int,
        default=1_750_000,
        help="Fail if map + places + routes exceed this size",
    )
    parser.add_argument(
        "--exclude-service",
        action="store_true",
        help="Drop service roads to reduce data size",
    )
    return parser.parse_args()


def highway_name(value: object) -> str | None:
    if isinstance(value, str):
        return value
    if isinstance(value, (list, tuple)):
        for item in value:
            if isinstance(item, str) and item in ROAD_CLASS:
                return item
    return None


def first_text(value: object) -> str | None:
    if isinstance(value, str) and value.strip():
        return value.strip()
    if isinstance(value, (list, tuple)):
        for item in value:
            if isinstance(item, str) and item.strip():
                return item.strip()
    return None


def filter_drive_edges(graph: nx.MultiDiGraph, exclude_service: bool) -> nx.MultiDiGraph:
    keep_edges: list[tuple[int, int, int]] = []
    for u, v, key, data in graph.edges(keys=True, data=True):
        road = highway_name(data.get("highway"))
        if road not in ROAD_CLASS:
            continue
        if exclude_service and road == "service":
            continue
        keep_edges.append((u, v, key))

    filtered = graph.edge_subgraph(keep_edges).copy()
    filtered.remove_nodes_from(list(nx.isolates(filtered)))
    if filtered.number_of_edges() == 0:
        raise RuntimeError(
            "No supported roads remain. Ensure the Overpass export contains highway ways."
        )
    return filtered


def largest_routable_component(graph: nx.MultiDiGraph) -> nx.MultiDiGraph:
    # Strong connectivity guarantees every generated place can route to every other place.
    largest = max(nx.strongly_connected_components(graph), key=len)
    result = graph.subgraph(largest).copy()
    if result.number_of_nodes() < 2:
        raise RuntimeError("The OSM file does not contain a routable connected road component.")
    return result


def edge_geometry(graph: nx.MultiDiGraph, u: int, v: int, data: dict) -> LineString:
    geometry = data.get("geometry")
    if isinstance(geometry, LineString):
        line = geometry
    else:
        line = LineString(
            [
                (float(graph.nodes[u]["x"]), float(graph.nodes[u]["y"])),
                (float(graph.nodes[v]["x"]), float(graph.nodes[v]["y"])),
            ]
        )

    ux = float(graph.nodes[u]["x"])
    uy = float(graph.nodes[u]["y"])
    coords = list(line.coords)
    if len(coords) >= 2:
        first_d2 = (coords[0][0] - ux) ** 2 + (coords[0][1] - uy) ** 2
        last_d2 = (coords[-1][0] - ux) ** 2 + (coords[-1][1] - uy) ** 2
        if last_d2 < first_d2:
            coords.reverse()
            line = LineString(coords)
    return line


def minimum_edge_data(graph: nx.MultiDiGraph, u: int, v: int) -> dict:
    edges = graph.get_edge_data(u, v)
    if not edges:
        raise RuntimeError(f"Missing route edge {u}->{v}")
    return min(edges.values(), key=lambda data: float(data.get("length", float("inf"))))


def graph_bounds(graph: nx.MultiDiGraph) -> tuple[float, float, float, float]:
    xs = [float(data["x"]) for _, data in graph.nodes(data=True)]
    ys = [float(data["y"]) for _, data in graph.nodes(data=True)]
    min_x, max_x = min(xs), max(xs)
    min_y, max_y = min(ys), max(ys)
    if math.isclose(min_x, max_x) or math.isclose(min_y, max_y):
        raise RuntimeError("Invalid map bounds.")
    return min_x, min_y, max_x, max_y


def quantize_point(
    x: float,
    y: float,
    bounds: tuple[float, float, float, float],
) -> tuple[int, int]:
    min_x, min_y, max_x, max_y = bounds
    qx = round((x - min_x) * UINT16_MAX / (max_x - min_x))
    qy = round((y - min_y) * UINT16_MAX / (max_y - min_y))
    return max(0, min(UINT16_MAX, qx)), max(0, min(UINT16_MAX, qy))


def quantize_coords(
    coords: Sequence[tuple[float, float]],
    bounds: tuple[float, float, float, float],
) -> list[tuple[int, int]]:
    result: list[tuple[int, int]] = []
    for x, y in coords:
        point = quantize_point(float(x), float(y), bounds)
        if not result or result[-1] != point:
            result.append(point)
    return result


def canonical_polyline(points: Sequence[tuple[int, int]]) -> tuple[tuple[int, int], ...]:
    forward = tuple(points)
    backward = tuple(reversed(points))
    return min(forward, backward)


def export_map(
    graph: nx.MultiDiGraph,
    output: Path,
    bounds: tuple[float, float, float, float],
    simplify_m: float,
) -> tuple[int, int]:
    segments: list[tuple[int, list[tuple[int, int]]]] = []
    seen: set[tuple[tuple[int, int], ...]] = set()
    total_points = 0

    for u, v, _key, data in graph.edges(keys=True, data=True):
        road = highway_name(data.get("highway"))
        if road not in ROAD_CLASS:
            continue
        line = edge_geometry(graph, u, v, data)
        if simplify_m > 0:
            line = line.simplify(simplify_m, preserve_topology=False)
        points = quantize_coords(list(line.coords), bounds)
        if len(points) < 2 or len(points) > UINT16_MAX:
            continue
        signature = canonical_polyline(points)
        if signature in seen:
            continue
        seen.add(signature)
        segments.append((ROAD_CLASS[road], points))
        total_points += len(points)

    output.parent.mkdir(parents=True, exist_ok=True)
    with output.open("wb") as fh:
        fh.write(struct.pack("<4sHHI", MAP_MAGIC, FORMAT_VERSION, 0, len(segments)))
        for road_class, points in segments:
            fh.write(struct.pack("<HBB", len(points), road_class, 0))
            for x, y in points:
                fh.write(struct.pack("<HH", x, y))
    return len(segments), total_points


def ascii_text(value: str) -> str:
    value = value.replace("Đ", "D").replace("đ", "d")
    value = unicodedata.normalize("NFKD", value).encode("ascii", "ignore").decode("ascii")
    value = re.sub(r"[^A-Za-z0-9 ._-]+", " ", value)
    return re.sub(r"\s+", " ", value).strip()


def node_road_name(graph: nx.MultiDiGraph, node: int) -> str | None:
    names: list[str] = []
    for _u, _v, _key, data in graph.out_edges(node, keys=True, data=True):
        name = first_text(data.get("name"))
        if name:
            names.append(name)
    for _u, _v, _key, data in graph.in_edges(node, keys=True, data=True):
        name = first_text(data.get("name"))
        if name:
            names.append(name)
    if not names:
        return None
    # Prefer the shortest useful label for the small TFT screen.
    return min(set(names), key=len)


def choose_spread_nodes(
    graph: nx.MultiDiGraph,
    rng: random.Random,
    count: int,
    preferred_separation_m: float,
) -> list[int]:
    if count < 2 or count > 32:
        raise ValueError("--place-count must be between 2 and 32")

    nodes = list(graph.nodes)
    if len(nodes) < count:
        raise RuntimeError(f"Only {len(nodes)} routable nodes are available for {count} places.")

    # Avoid very weak dead-end-like nodes where possible; strong connectivity already
    # guarantees routing, but junction/road nodes make nicer demo locations.
    candidates = [n for n in nodes if graph.degree(n) >= 2]
    if len(candidates) < count:
        candidates = nodes

    chosen = [rng.choice(candidates)]
    sample_size = min(len(candidates), 1200)

    while len(chosen) < count:
        pool = rng.sample(candidates, sample_size) if len(candidates) > sample_size else candidates
        scored: list[tuple[float, int]] = []
        for node in pool:
            if node in chosen:
                continue
            x = float(graph.nodes[node]["x"])
            y = float(graph.nodes[node]["y"])
            minimum = min(
                math.hypot(x - float(graph.nodes[other]["x"]), y - float(graph.nodes[other]["y"]))
                for other in chosen
            )
            # Add mild randomness while keeping the points distributed over the district.
            scored.append((minimum * rng.uniform(0.90, 1.10), node))

        if not scored:
            break
        scored.sort(reverse=True)
        best_distance, best_node = scored[0]
        if best_distance < preferred_separation_m and len(chosen) < count:
            # Farthest-point sampling still gives the best remaining location.
            pass
        chosen.append(best_node)

    if len(chosen) != count:
        raise RuntimeError("Could not choose the requested number of locations.")
    return chosen


def build_places(
    graph: nx.MultiDiGraph,
    nodes: Sequence[int],
    bounds: tuple[float, float, float, float],
) -> list[Place]:
    places: list[Place] = []
    used_names: set[str] = set()
    for index, node in enumerate(nodes, start=1):
        road = node_road_name(graph, node)
        if road:
            base = ascii_text(road)
            candidate = f"P{index} {base}" if base else f"Diem {index}"
        else:
            candidate = f"Diem {index}"
        candidate = candidate[: PLACE_NAME_BYTES - 1].strip()
        if not candidate or candidate in used_names:
            candidate = f"Diem {index}"
        used_names.add(candidate)
        qx, qy = quantize_point(
            float(graph.nodes[node]["x"]),
            float(graph.nodes[node]["y"]),
            bounds,
        )
        places.append(Place(int(node), qx, qy, candidate))
    return places


def export_places(output: Path, places: Sequence[Place]) -> None:
    with output.open("wb") as fh:
        fh.write(struct.pack("<4sHHI", PLACES_MAGIC, FORMAT_VERSION, 0, len(places)))
        for place in places:
            encoded = place.name.encode("ascii", "replace")[: PLACE_NAME_BYTES - 1]
            encoded += b"\0" * (PLACE_NAME_BYTES - len(encoded))
            fh.write(struct.pack("<HH24sI", place.x, place.y, encoded, 0))


def route_geometry(
    graph: nx.MultiDiGraph,
    route: Sequence[int],
    simplify_m: float,
) -> tuple[list[tuple[float, float]], list[int]]:
    """Return projected route coordinates and the point index of every graph node."""
    points: list[tuple[float, float]] = []
    node_indices: list[int] = [0]

    for edge_index, (u, v) in enumerate(zip(route, route[1:])):
        data = minimum_edge_data(graph, u, v)
        line = edge_geometry(graph, u, v, data)
        if simplify_m > 0:
            line = line.simplify(simplify_m, preserve_topology=False)
        coords = [(float(x), float(y)) for x, y in line.coords]
        if edge_index > 0 and points and coords and points[-1] == coords[0]:
            coords = coords[1:]
        for point in coords:
            if not points or points[-1] != point:
                points.append(point)
        node_indices.append(len(points) - 1)

    if len(points) < 2:
        raise RuntimeError("Generated route geometry is empty.")
    return points, node_indices


def cumulative_distances(points: Sequence[tuple[float, float]]) -> list[float]:
    result = [0.0]
    for previous, current in zip(points, points[1:]):
        result.append(result[-1] + math.hypot(current[0] - previous[0], current[1] - previous[1]))
    return result


def normalized_turn_degrees(
    previous: tuple[float, float],
    current: tuple[float, float],
    following: tuple[float, float],
) -> float:
    incoming = math.atan2(current[1] - previous[1], current[0] - previous[0])
    outgoing = math.atan2(following[1] - current[1], following[0] - current[0])
    delta = math.degrees(outgoing - incoming)
    while delta <= -180.0:
        delta += 360.0
    while delta > 180.0:
        delta -= 360.0
    return delta


def point_index_at_distance(cumulative: Sequence[float], target_m: float) -> int:
    low, high = 0, len(cumulative) - 1
    while low < high:
        middle = (low + high) // 2
        if cumulative[middle] < target_m:
            low = middle + 1
        else:
            high = middle
    if low > 0 and abs(cumulative[low - 1] - target_m) < abs(cumulative[low] - target_m):
        return low - 1
    return low


def build_steps(
    points: Sequence[tuple[float, float]],
    node_indices: Sequence[int],
    max_leg_m: float,
    turn_threshold_deg: float,
) -> list[NavStep]:
    cumulative = cumulative_distances(points)
    total_length = cumulative[-1]

    # point_index -> (maneuver, angle, priority). Turns outrank straight checkpoints.
    candidates: dict[int, tuple[int, int, int]] = {0: (MANEUVER_START, 0, 3)}

    last_turn_distance = 0.0
    for point_index in node_indices[1:-1]:
        if point_index <= 0 or point_index >= len(points) - 1:
            continue
        angle = normalized_turn_degrees(
            points[point_index - 1], points[point_index], points[point_index + 1]
        )
        if abs(angle) < turn_threshold_deg:
            continue
        if cumulative[point_index] - last_turn_distance < 45.0:
            continue
        if abs(angle) >= 150.0:
            maneuver = MANEUVER_UTURN
        elif angle > 0:
            maneuver = MANEUVER_LEFT
        else:
            maneuver = MANEUVER_RIGHT
        candidates[point_index] = (maneuver, round(angle), 2)
        last_turn_distance = cumulative[point_index]

    candidates[len(points) - 1] = (MANEUVER_ARRIVE, 0, 4)

    # Insert straight checkpoints so one button press never jumps an excessively long distance.
    ordered = sorted(candidates)
    for start_index, end_index in zip(ordered, ordered[1:]):
        start_m = cumulative[start_index]
        end_m = cumulative[end_index]
        span = end_m - start_m
        if span <= max_leg_m:
            continue
        insert_count = int(span // max_leg_m)
        for number in range(1, insert_count + 1):
            target = start_m + span * number / (insert_count + 1)
            point_index = point_index_at_distance(cumulative, target)
            if point_index not in candidates and 0 < point_index < len(points) - 1:
                candidates[point_index] = (MANEUVER_STRAIGHT, 0, 1)

    steps: list[NavStep] = []
    previous_distance = 0.0
    for point_index in sorted(candidates):
        maneuver, angle, _priority = candidates[point_index]
        current_distance = cumulative[point_index]
        distance_from_previous = max(0, round(current_distance - previous_distance))
        steps.append(
            NavStep(
                point_index=point_index,
                distance_from_previous_m=min(UINT16_MAX, distance_from_previous),
                turn_angle_deg=max(-180, min(180, angle)),
                maneuver=maneuver,
            )
        )
        previous_distance = current_distance

    # Avoid tiny straight checkpoints immediately beside turns after quantization.
    cleaned: list[NavStep] = []
    for step in steps:
        if (
            cleaned
            and step.maneuver == MANEUVER_STRAIGHT
            and step.distance_from_previous_m < 80
        ):
            continue
        cleaned.append(step)
    if len(cleaned) < 2:
        raise RuntimeError("A route must contain at least start and arrival steps.")
    return cleaned


def build_all_routes(
    graph: nx.MultiDiGraph,
    places: Sequence[Place],
    bounds: tuple[float, float, float, float],
    route_simplify_m: float,
    max_leg_m: float,
    turn_threshold_deg: float,
) -> list[RouteRecord]:
    routes: list[RouteRecord] = []

    for source_index, source_place in enumerate(places):
        lengths, paths = nx.single_source_dijkstra(graph, source_place.node, weight="length")
        for target_index, target_place in enumerate(places):
            if source_index == target_index:
                continue
            if target_place.node not in paths:
                raise RuntimeError(f"No route from place {source_index} to {target_index}")
            route_nodes = paths[target_place.node]
            projected_points, node_indices = route_geometry(
                graph, route_nodes, route_simplify_m
            )
            quantized = quantize_coords(projected_points, bounds)
            # The quantized cleanup can only remove consecutive duplicates. Rebuild the
            # step geometry on projected points, then map each step to a proportional
            # quantized index. With the chosen projection this normally remains 1:1.
            steps_projected = build_steps(
                projected_points,
                node_indices,
                max_leg_m=max_leg_m,
                turn_threshold_deg=turn_threshold_deg,
            )
            if len(quantized) != len(projected_points):
                mapped_steps: list[NavStep] = []
                for step in steps_projected:
                    ratio = step.point_index / max(1, len(projected_points) - 1)
                    mapped_index = round(ratio * (len(quantized) - 1))
                    mapped_steps.append(
                        NavStep(
                            mapped_index,
                            step.distance_from_previous_m,
                            step.turn_angle_deg,
                            step.maneuver,
                        )
                    )
                steps = mapped_steps
            else:
                steps = steps_projected

            if len(quantized) > UINT16_MAX:
                raise RuntimeError("A route has too many points for the current binary format.")
            if len(steps) > UINT16_MAX:
                raise RuntimeError("A route has too many navigation steps.")
            routes.append(
                RouteRecord(
                    source=source_index,
                    target=target_index,
                    points=quantized,
                    steps=steps,
                    length_m=round(float(lengths[target_place.node])),
                )
            )
    return routes


def export_routes(output: Path, place_count: int, routes: Sequence[RouteRecord]) -> None:
    # Header: magic, version, placeCount, routeCount, reserved, directoryBytes.
    header_size = struct.calcsize("<4sHHHHI")
    entry_size = struct.calcsize("<BBHHHII")
    directory_bytes = entry_size * len(routes)
    data_offset = header_size + directory_bytes

    entries: list[bytes] = []
    blocks: list[bytes] = []
    current_offset = data_offset

    for route in routes:
        block = bytearray()
        for x, y in route.points:
            block.extend(struct.pack("<HH", x, y))
        for step in route.steps:
            block.extend(
                struct.pack(
                    "<HHhBB",
                    step.point_index,
                    step.distance_from_previous_m,
                    step.turn_angle_deg,
                    step.maneuver,
                    0,
                )
            )
        entries.append(
            struct.pack(
                "<BBHHHII",
                route.source,
                route.target,
                len(route.points),
                len(route.steps),
                0,
                route.length_m,
                current_offset,
            )
        )
        blocks.append(bytes(block))
        current_offset += len(block)

    with output.open("wb") as fh:
        fh.write(
            struct.pack(
                "<4sHHHHI",
                ROUTES_MAGIC,
                FORMAT_VERSION,
                place_count,
                len(routes),
                0,
                directory_bytes,
            )
        )
        for entry in entries:
            fh.write(entry)
        for block in blocks:
            fh.write(block)


def main() -> int:
    args = parse_args()
    osm_file = args.osm_file.resolve()
    output_dir = args.output_dir.resolve()

    if not osm_file.is_file():
        print(f"Input file not found: {osm_file}", file=sys.stderr)
        return 2

    print(f"Reading: {osm_file}")
    graph = ox.graph.graph_from_xml(
        osm_file,
        bidirectional=False,
        simplify=True,
        retain_all=True,
    )
    graph = filter_drive_edges(graph, args.exclude_service)
    graph = largest_routable_component(graph)
    graph = ox.projection.project_graph(graph)
    bounds = graph_bounds(graph)

    rng = random.Random(args.seed)
    place_nodes = choose_spread_nodes(
        graph,
        rng,
        count=args.place_count,
        preferred_separation_m=args.place_min_separation_m,
    )
    places = build_places(graph, place_nodes, bounds)

    output_dir.mkdir(parents=True, exist_ok=True)
    map_path = output_dir / "map.bin"
    places_path = output_dir / "places.bin"
    routes_path = output_dir / "routes.bin"
    metadata_path = output_dir / "metadata.json"

    print("Writing map.bin...")
    segment_count, map_point_count = export_map(
        graph, map_path, bounds, args.simplify_m
    )
    print(f"Generating {len(places) * (len(places) - 1)} routes...")
    routes = build_all_routes(
        graph,
        places,
        bounds,
        route_simplify_m=args.route_simplify_m,
        max_leg_m=args.max_leg_m,
        turn_threshold_deg=args.turn_threshold_deg,
    )
    export_places(places_path, places)
    export_routes(routes_path, len(places), routes)

    # Remove the legacy one-route file so users do not mistake it for current data.
    legacy_route = output_dir / "route.bin"
    if legacy_route.exists():
        legacy_route.unlink()

    files = {
        "map.bin": map_path.stat().st_size,
        "places.bin": places_path.stat().st_size,
        "routes.bin": routes_path.stat().st_size,
    }
    total_bytes = sum(files.values())
    route_points = [len(route.points) for route in routes]
    route_steps = [len(route.steps) for route in routes]
    route_lengths = [route.length_m for route in routes]

    metadata = {
        "input": str(osm_file),
        "format_version": FORMAT_VERSION,
        "seed": args.seed,
        "projected_crs": str(graph.graph.get("crs", "unknown")),
        "nodes": graph.number_of_nodes(),
        "directed_edges": graph.number_of_edges(),
        "map_segments": segment_count,
        "map_points": map_point_count,
        "places": [
            {
                "index": index,
                "name": place.name,
                "osm_node": place.node,
                "x": place.x,
                "y": place.y,
            }
            for index, place in enumerate(places)
        ],
        "route_count": len(routes),
        "route_length_m": {
            "min": min(route_lengths),
            "max": max(route_lengths),
            "average": round(sum(route_lengths) / len(route_lengths), 1),
        },
        "route_points": {
            "min": min(route_points),
            "max": max(route_points),
            "average": round(sum(route_points) / len(route_points), 1),
        },
        "navigation_steps": {
            "min": min(route_steps),
            "max": max(route_steps),
            "average": round(sum(route_steps) / len(route_steps), 1),
        },
        "files": files,
        "total_bytes": total_bytes,
        "bounds_projected": {
            "min_x": bounds[0],
            "min_y": bounds[1],
            "max_x": bounds[2],
            "max_y": bounds[3],
        },
    }
    metadata_path.write_text(
        json.dumps(metadata, indent=2, ensure_ascii=False), encoding="utf-8"
    )

    print(json.dumps(metadata, indent=2, ensure_ascii=False))
    if total_bytes > args.max_total_bytes:
        print(
            "\nERROR: generated binary data exceeds the configured LittleFS budget.\n"
            "Retry with --exclude-service, larger --simplify-m/--route-simplify-m, "
            "or a smaller OSM area.",
            file=sys.stderr,
        )
        return 3

    print(f"\nCreated {map_path}")
    print(f"Created {places_path}")
    print(f"Created {routes_path}")
    print(f"Created {metadata_path}")
    print(f"Total binary data: {total_bytes:,} bytes")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
