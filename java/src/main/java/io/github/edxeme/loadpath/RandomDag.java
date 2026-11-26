package io.github.edxeme.loadpath;

import java.util.HashSet;
import java.util.Set;

/**
 * Deterministic random DAG generator: an LCG-64 stream drives both task
 * durations and precedence edges, so every port builds the same graph
 * from the same seed.
 */
public final class RandomDag {

    private RandomDag() {
    }

    public static Cpm generate(int taskCount, int fanout, long seed) {
        if (taskCount <= 0 || fanout <= 0) {
            throw new IllegalArgumentException("taskCount and fanout must be positive");
        }
        long state = seed;
        Cpm cpm = new Cpm();
        for (int i = 0; i < taskCount; i++) {
            state = state * 6364136223846793005L + 1442695040888963407L;
            int duration = 1 + (int) Long.remainderUnsigned(state >>> 32, 10);
            cpm.addTask(new Task("t" + i, duration));
        }
        for (int i = 1; i < taskCount; i++) {
            boolean[] picked = new boolean[i];
            int added = 0;
            while (added < Math.min(fanout, i)) {
                state = state * 6364136223846793005L + 1442695040888963407L;
                int pick = (int) Long.remainderUnsigned(state >>> 32, i);
                if (!picked[pick]) {
                    picked[pick] = true;
                    added++;
                }
            }
            for (int p = 0; p < i; p++) {
                if (picked[p]) {
                    cpm.addDependency(new Edge("t" + p, "t" + i));
                }
            }
        }
        return cpm;
    }
}
