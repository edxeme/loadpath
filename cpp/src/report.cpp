#include <loadpath/cpm.hpp>

#include <iomanip>
#include <sstream>

namespace loadpath {

std::string render(const Cpm& cpm) {
    const std::vector<TaskTimes> rows = cpm.schedule();
    std::ostringstream out;
    out << "tasks: " << rows.size() << "\n";
    out << "makespan: " << fmt_number(cpm.makespan()) << "\n";

    const std::vector<std::vector<std::string>> paths = cpm.critical_paths();
    out << "critical paths: " << paths.size() << "\n";
    for (const std::vector<std::string>& path : paths) {
        out << "  ";
        for (std::size_t i = 0; i < path.size(); ++i) {
            if (i != 0) {
                out << " -> ";
            }
            out << path[i];
        }
        out << "\n";
    }

    out << "schedule:\n";
    for (const TaskTimes& row : rows) {
        out << "  " << std::left << std::setw(12) << row.name
            << "es=" << fmt_number(row.early_start)
            << " ef=" << fmt_number(row.early_finish)
            << " ls=" << fmt_number(row.late_start)
            << " lf=" << fmt_number(row.late_finish)
            << " float=" << fmt_number(row.total_float) << "\n";
    }

    std::string line;
    out << "gantt (scale=2):\n";
    std::istringstream gantt(cpm.to_gantt(2));
    while (std::getline(gantt, line)) {
        if (!line.empty()) {
            out << "  " << line << "\n";
        }
    }

    out << "mermaid:\n";
    std::istringstream mermaid(cpm.to_mermaid());
    while (std::getline(mermaid, line)) {
        if (!line.empty()) {
            out << "  " << line << "\n";
        }
    }
    return out.str();
}

}  // namespace loadpath
