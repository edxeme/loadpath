package io.github.edxeme.loadpath;

import java.io.IOException;
import java.nio.file.Files;
import java.nio.file.Path;

/** Loads a TSV schedule into a {@link Cpm}. */
public final class Tsv {

    private Tsv() {
    }

    /**
     * Parses a TSV schedule file. Blank lines and {@code #} comments are
     * skipped; {@code expect_*} annotations (test-suite concerns) are
     * ignored so fixture files double as CLI input.
     */
    public static Cpm load(Path path) throws IOException {
        Cpm cpm = new Cpm();
        for (String line : Files.readAllLines(path)) {
            if (line.isBlank() || line.startsWith("#") || line.startsWith("expect_")) {
                continue;
            }
            String[] parts = line.split("\t");
            switch (parts[0]) {
                case "task" -> cpm.addTask(new Task(parts[1], Double.parseDouble(parts[2])));
                case "edge" -> cpm.addDependency(new Edge(parts[1], parts[2]));
                default -> throw new IllegalStateException("bad line: " + line);
            }
        }
        return cpm;
    }
}
