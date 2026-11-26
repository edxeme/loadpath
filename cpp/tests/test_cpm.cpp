#include <loadpath/cpm.hpp>

#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include "test_kit.hpp"

using loadpath::Cpm;

namespace {

std::vector<std::string> split(const std::string& line, char delimiter) {
    std::vector<std::string> parts;
    std::string item;
    std::istringstream stream(line);
    while (std::getline(stream, item, delimiter)) {
        parts.push_back(item);
    }
    return parts;
}

std::string join(const std::vector<std::string>& parts, char delimiter) {
    std::string out;
    for (std::size_t i = 0; i < parts.size(); ++i) {
        if (i != 0) {
            out.push_back(delimiter);
        }
        out += parts[i];
    }
    return out;
}

/// Runs every TSV case under the repo-root fixtures directory.
void check_shared_fixtures() {
    for (const char* base : {"fixtures", "../fixtures"}) {
        const std::string dir = std::string(base) + "/cases";
        // Probe with a known case; directories are not portable to open
        // with ifstream, so discovery stays explicit.
        std::ifstream probe(dir + std::string("/parallel-branches.tsv"));
        if (!probe.good()) {
            continue;
        }
        probe.close();
        const char* names[] = {
            "diamond-slack.tsv", "parallel-branches.tsv", "small-house.tsv", "tied-branches.tsv"};
        for (const char* name : names) {
            std::ifstream file(dir + "/" + name);
            CHECK(file.good());
            if (!file.good()) {
                continue;
            }
            Cpm cpm;
            std::string expected_path;
            double expected_makespan = 0.0;
            std::unordered_map<std::string, double> expected_floats;
            std::string line;
            while (std::getline(file, line)) {
                if (line.empty() || line[0] == '#') {
                    continue;
                }
                const std::vector<std::string> parts = split(line, '\t');
                if (parts[0] == "task") {
                    cpm.add_task(parts[1], std::stod(parts[2]));
                } else if (parts[0] == "edge") {
                    cpm.add_dependency(parts[1], parts[2]);
                } else if (parts[0] == "expect_path") {
                    expected_path = parts[1];
                } else if (parts[0] == "expect_makespan") {
                    expected_makespan = std::stod(parts[1]);
                } else if (parts[0] == "expect_float") {
                    expected_floats[parts[1]] = std::stod(parts[2]);
                }
            }
            CHECK_NEAR(cpm.makespan(), expected_makespan, 1e-9);
            if (!expected_path.empty()) {
                CHECK(join(cpm.critical_path(), ',') == expected_path);
            }
            std::unordered_map<std::string, double> floats;
            for (const loadpath::TaskTimes& row : cpm.schedule()) {
                floats[row.name] = row.total_float;
            }
            for (const auto& [name, value] : expected_floats) {
                CHECK_NEAR(floats.at(name), value, 1e-9);
            }
        }
        return;
    }
    CHECK(false);  // fixtures directory not found
}

}  // namespace

TEST(textbook_case_matches_closed_form) {
    Cpm cpm;
    cpm.add_task("start", 0)
        .add_task("excavate", 4)
        .add_task("foundation", 6)
        .add_task("walls", 8)
        .add_task("roof", 3)
        .add_task("finish", 5)
        .add_dependency("start", "excavate")
        .add_dependency("excavate", "foundation")
        .add_dependency("foundation", "walls")
        .add_dependency("walls", "roof")
        .add_dependency("roof", "finish");

    CHECK_NEAR(cpm.makespan(), 26.0, 1e-9);
    CHECK(join(cpm.critical_path(), ',') == "start,excavate,foundation,walls,roof,finish");
}

TEST(parallel_branches_pick_the_longer_one) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("short", 3)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "short")
        .add_dependency("a", "long")
        .add_dependency("short", "z")
        .add_dependency("long", "z");

    CHECK_NEAR(cpm.makespan(), 10.0, 1e-9);
    CHECK(join(cpm.critical_path(), ',') == "a,long,z");
}

TEST(diamond_slack_is_not_critical) {
    Cpm cpm;
    cpm.add_task("s", 1)
        .add_task("heavy", 9)
        .add_task("light", 2)
        .add_dependency("s", "heavy")
        .add_dependency("s", "light");

    const auto finish = cpm.earliest_finish();
    CHECK_NEAR(finish.at("heavy"), 10.0, 1e-9);
    CHECK_NEAR(finish.at("light"), 3.0, 1e-9);
    CHECK(join(cpm.critical_path(), ',') == "s,heavy");
}

TEST(tied_branches_produce_two_critical_paths) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("p", 3)
        .add_task("q", 3)
        .add_task("z", 1)
        .add_dependency("a", "p")
        .add_dependency("a", "q")
        .add_dependency("p", "z")
        .add_dependency("q", "z");

    CHECK_NEAR(cpm.makespan(), 6.0, 1e-9);
    const auto paths = cpm.critical_paths();
    CHECK(paths.size() == 2);
    if (paths.size() == 2) {
        CHECK(join(paths[0], ',') == "a,p,z");
        CHECK(join(paths[1], ',') == "a,q,z");
    }
    CHECK(join(cpm.critical_tasks(), ',') == "a,p,q,z");
}

TEST(slack_branches_are_not_critical_paths) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("short", 3)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "short")
        .add_dependency("a", "long")
        .add_dependency("short", "z")
        .add_dependency("long", "z");

    const auto paths = cpm.critical_paths();
    CHECK(paths.size() == 1);
    if (paths.size() == 1) {
        CHECK(join(paths[0], ',') == "a,long,z");
    }
}

TEST(mermaid_marks_binding_critical_edges_as_heavy) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("short", 3)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "short")
        .add_dependency("a", "long")
        .add_dependency("short", "z")
        .add_dependency("long", "z");

    const std::string expected =
        "graph LR\n"
        "    a[\"a (2)\"] --> short[\"short (3)\"]\n"
        "    a[\"a (2)\"] ==> long[\"long (7)\"]\n"
        "    short[\"short (3)\"] --> z[\"z (1)\"]\n"
        "    long[\"long (7)\"] ==> z[\"z (1)\"]\n";
    CHECK(cpm.to_mermaid() == expected);
}

TEST(report_matches_the_cross_port_golden) {
    std::ifstream file("../fixtures/cases/parallel-branches.tsv");
    CHECK(file.good());
    if (!file.good()) {
        return;
    }
    const loadpath::Cpm cpm = loadpath::load_tsv(file);

    const std::string expected =
        "tasks: 4\n"
        "makespan: 10\n"
        "critical paths: 1\n"
        "  a -> long -> z\n"
        "schedule:\n"
        "  a           es=0 ef=2 ls=0 lf=2 float=0\n"
        "  short       es=2 ef=5 ls=6 lf=9 float=4\n"
        "  long        es=2 ef=9 ls=2 lf=9 float=0\n"
        "  z           es=9 ef=10 ls=9 lf=10 float=0\n"
        "gantt (scale=2):\n"
        "  a           |####                |\n"
        "  short       |    ######........  |\n"
        "  long        |    ##############  |\n"
        "  z           |                  ##|\n"
        "mermaid:\n"
        "  graph LR\n"
        "      a[\"a (2)\"] --> short[\"short (3)\"]\n"
        "      a[\"a (2)\"] ==> long[\"long (7)\"]\n"
        "      short[\"short (3)\"] --> z[\"z (1)\"]\n"
        "      long[\"long (7)\"] ==> z[\"z (1)\"]\n";
    CHECK(loadpath::render(cpm) == expected);
}

TEST(dot_marks_binding_critical_edges_as_bold) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("short", 3)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "short")
        .add_dependency("a", "long")
        .add_dependency("short", "z")
        .add_dependency("long", "z");

    const std::string expected =
        "digraph loadpath {\n"
        "  rankdir=LR;\n"
        "  a [label=\"a (2)\"];\n"
        "  short [label=\"short (3)\"];\n"
        "  long [label=\"long (7)\"];\n"
        "  z [label=\"z (1)\"];\n"
        "  a -> short;\n"
        "  a -> long [style=bold];\n"
        "  short -> z;\n"
        "  long -> z [style=bold];\n"
        "}\n";
    CHECK(cpm.to_dot() == expected);
}

TEST(gantt_draws_work_bars_and_float_dots) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("short", 3)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "short")
        .add_dependency("a", "long")
        .add_dependency("short", "z")
        .add_dependency("long", "z");

    const std::string expected =
        "a           |####                |\n"
        "short       |    ######........  |\n"
        "long        |    ##############  |\n"
        "z           |                  ##|\n";
    CHECK(cpm.to_gantt(2) == expected);
}

TEST(same_seed_builds_the_same_graph) {
    const loadpath::Cpm first = loadpath::generate_random_dag(200, 2, 42);
    const loadpath::Cpm second = loadpath::generate_random_dag(200, 2, 42);

    CHECK_NEAR(first.makespan(), second.makespan(), 1e-9);
    CHECK(first.critical_paths() == second.critical_paths());
}

/// Pinned against the Java and Rust ports: the LCG-64 stream builds the
/// identical graph everywhere, so the makespan must agree to the digit.
TEST(seed_forty_two_matches_the_cross_port_vector) {
    const loadpath::Cpm dag = loadpath::generate_random_dag(200, 2, 42);

    CHECK_NEAR(dag.makespan(), 134.0, 1e-9);
    CHECK(dag.critical_paths().size() == 2);
}

TEST(cycle_is_rejected) {
    Cpm cpm;
    cpm.add_task("a", 1)
        .add_task("b", 2)
        .add_task("c", 3)
        .add_dependency("a", "b")
        .add_dependency("b", "c")
        .add_dependency("c", "a");

    CHECK(throws_any([&] { (void)cpm.earliest_finish(); }));
}

TEST(backward_pass_assigns_slack_to_the_light_branch) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("short", 3)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "short")
        .add_dependency("a", "long")
        .add_dependency("short", "z")
        .add_dependency("long", "z");

    std::unordered_map<std::string, loadpath::TaskTimes> by_name;
    for (const loadpath::TaskTimes& row : cpm.schedule()) {
        by_name[row.name] = row;
    }
    CHECK_NEAR(by_name.at("short").total_float, 4.0, 1e-9);
    CHECK_NEAR(by_name.at("short").late_finish, 9.0, 1e-9);
    CHECK_NEAR(by_name.at("long").total_float, 0.0, 1e-9);
    CHECK_NEAR(by_name.at("a").late_finish, 2.0, 1e-9);
    CHECK_NEAR(by_name.at("z").total_float, 0.0, 1e-9);
    CHECK(join(cpm.critical_tasks(), ',') == "a,long,z");
}

TEST(chain_schedule_is_fully_critical) {
    Cpm cpm;
    cpm.add_task("only", 5)
        .add_task("then", 3)
        .add_dependency("only", "then");

    for (const loadpath::TaskTimes& row : cpm.schedule()) {
        CHECK_NEAR(row.total_float, 0.0, 1e-9);
    }
    CHECK_NEAR(cpm.makespan(), 8.0, 1e-9);
}

TEST(analysis_is_repeatable) {
    Cpm cpm;
    cpm.add_task("a", 2)
        .add_task("long", 7)
        .add_task("z", 1)
        .add_dependency("a", "long")
        .add_dependency("long", "z");

    const auto first = cpm.critical_path();
    const auto second = cpm.critical_path();
    CHECK(first == second);
}

TEST(shared_fixtures_stay_consistent) {
    check_shared_fixtures();
}

int main() {
    return testkit::run_all();
}
