package io.github.edxeme.loadpath;

import java.util.List;

/**
 * Renders a full analysis report: makespan, every critical path, the
 * schedule table, and the Mermaid diagram. Byte-identical across ports.
 */
public final class Report {

    private Report() {
    }

    public static String render(Cpm cpm) {
        List<TaskTimes> rows = cpm.schedule();
        StringBuilder out = new StringBuilder();
        out.append("tasks: ").append(rows.size()).append('\n');
        out.append("makespan: ").append(trim(cpm.makespan())).append('\n');
        List<List<String>> paths = cpm.criticalPaths();
        out.append("critical paths: ").append(paths.size()).append('\n');
        for (List<String> path : paths) {
            out.append("  ").append(String.join(" -> ", path)).append('\n');
        }
        out.append("schedule:\n");
        for (TaskTimes row : rows) {
            out.append("  ").append(String.format("%-12s", row.name()))
                    .append("es=").append(trim(row.earlyStart()))
                    .append(" ef=").append(trim(row.earlyFinish()))
                    .append(" ls=").append(trim(row.lateStart()))
                    .append(" lf=").append(trim(row.lateFinish()))
                    .append(" float=").append(trim(row.totalFloat()))
                    .append('\n');
        }
        out.append("gantt (scale=2):\n");
        for (String line : cpm.toGantt(2).split("\n")) {
            if (!line.isEmpty()) {
                out.append("  ").append(line).append('\n');
            }
        }
        out.append("mermaid:\n");
        for (String line : cpm.toMermaid().split("\n")) {
            if (!line.isEmpty()) {
                out.append("  ").append(line).append('\n');
            }
        }
        return out.toString();
    }

    private static String trim(double value) {
        return value == Math.rint(value)
                ? String.valueOf((long) value)
                : String.valueOf(value);
    }
}
