# Changelog

## 0.5.0 - 2026-11-23

- Added: Graphviz DOT export (`toDot()` / `to_dot()`) with bold binding
  critical edges.
- Added: ASCII Gantt chart in the report and `toGantt(scale)` / `to_gantt()`
  API — `#` over the work span, `.` over the float.
- Added: deterministic random-DAG generator (LCG-64) and a `bench` mode in
  every CLI; the seed-42 makespan is pinned as a cross-port vector.
- Added: CI bench smoke tests.

## 0.4.0 - 2026-11-20

- Added: `loadpath` CLI in every port rendering a full report (makespan,
  critical paths, schedule table, Mermaid diagram) from a TSV schedule.
- Added: shared TSV loader; fixture files double as CLI input.
- Added: CI smoke tests running each CLI on a shared fixture.
- The report output is byte-identical across ports, pinned by golden tests.

## 0.3.0 - 2026-11-14

- Added: multiple critical paths via DFS over binding critical edges.
- Added: Mermaid export with heavy arrows on binding critical edges.

## 0.2.0 - 2026-11-10

- Added: backward pass with late start/finish and total float per task.
- Added: `critical_tasks()` collecting the zero-float set.

## 0.1.0 - 2026-10-27

- Added: critical-path solver over a weighted task DAG in Java, Rust, and
  C++, validated against shared TSV fixtures.
