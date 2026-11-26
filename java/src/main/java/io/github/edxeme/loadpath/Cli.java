package io.github.edxeme.loadpath;

import java.io.IOException;
import java.nio.file.Path;

/** Usage: {@code java -cp java/target/classes io.github.edxeme.loadpath.Cli schedule.tsv} */
public final class Cli {

    private Cli() {
    }

    public static void main(String[] args) throws IOException {
        if (args.length >= 1 && args[0].equals("bench")) {
            if (args.length != 4) {
                System.err.println("usage: loadpath bench <tasks> <fanout> <seed>");
                System.exit(2);
            }
            bench(Integer.parseInt(args[1]), Integer.parseInt(args[2]), Long.parseLong(args[3]));
            return;
        }
        if (args.length != 1) {
            System.err.println("usage: loadpath <schedule.tsv>");
            System.exit(2);
        }
        System.out.print(Report.render(Tsv.load(Path.of(args[0]))));
    }

    private static void bench(int taskCount, int fanout, long seed) {
        Cpm dag = RandomDag.generate(taskCount, fanout, seed);
        long best = Long.MAX_VALUE;
        for (int run = 0; run < 5; run++) {
            long start = System.nanoTime();
            dag.schedule();
            dag.criticalPaths();
            long end = System.nanoTime();
            best = Math.min(best, end - start);
        }
        System.out.println("tasks: " + taskCount);
        System.out.println("fanout: " + fanout);
        System.out.println("seed: " + seed);
        System.out.println("makespan: " + trim(dag.makespan()));
        System.out.printf("min of 5 runs: %.3f ms%n", best / 1e6);
    }

    private static String trim(double value) {
        return value == Math.rint(value)
                ? String.valueOf((long) value)
                : String.valueOf(value);
    }
}
