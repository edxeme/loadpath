package io.github.edxeme.loadpath;

import org.junit.jupiter.api.Test;

import java.util.List;

import static org.junit.jupiter.api.Assertions.assertEquals;

class RandomDagTest {

    @Test
    void sameSeedBuildsTheSameGraph() {
        Cpm first = RandomDag.generate(200, 2, 42);
        Cpm second = RandomDag.generate(200, 2, 42);

        assertEquals(first.makespan(), second.makespan(), 1e-9);
        assertEquals(first.criticalPaths(), second.criticalPaths());
    }

    /**
     * Pinned against the Rust and C++ ports: the LCG-64 stream builds the
     * identical graph everywhere, so the makespan must agree to the digit.
     */
    @Test
    void seedFortyTwoMatchesTheCrossPortVector() {
        Cpm dag = RandomDag.generate(200, 2, 42);

        assertEquals(134.0, dag.makespan(), 1e-9);
        assertEquals(2, dag.criticalPaths().size());
    }

    @Test
    void fanoutIsCappedByAvailability() {
        Cpm dag = RandomDag.generate(3, 5, 7);

        dag.earliestFinish(); // throws if the graph is broken
        assertEquals(3, dag.criticalTasks().size() + 0); // sanity: solvable
        assertEquals(List.of("t0"), dag.criticalPaths().get(0).subList(0, 1));
    }
}
