package io.github.edxeme.loadpath;

import java.io.IOException;
import java.nio.file.Path;

/** Usage: {@code java -cp java/target/classes io.github.edxeme.loadpath.Cli schedule.tsv} */
public final class Cli {

    private Cli() {
    }

    public static void main(String[] args) throws IOException {
        if (args.length != 1) {
            System.err.println("usage: loadpath <schedule.tsv>");
            System.exit(2);
        }
        System.out.print(Report.render(Tsv.load(Path.of(args[0]))));
    }
}
