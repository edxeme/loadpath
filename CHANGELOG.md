# Changelog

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
