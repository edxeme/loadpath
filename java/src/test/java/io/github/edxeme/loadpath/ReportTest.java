package io.github.edxeme.loadpath;

import org.junit.jupiter.api.Test;

import java.nio.file.Path;

import static org.junit.jupiter.api.Assertions.assertEquals;

class ReportTest {

    @Test
    void reportMatchesTheCrossPortGolden() throws Exception {
        Cpm cpm = Tsv.load(Path.of("..", "fixtures", "cases", "parallel-branches.tsv"));

        String expected = """
                tasks: 4
                makespan: 10
                critical paths: 1
                  a -> long -> z
                schedule:
                  a           es=0 ef=2 ls=0 lf=2 float=0
                  short       es=2 ef=5 ls=6 lf=9 float=4
                  long        es=2 ef=9 ls=2 lf=9 float=0
                  z           es=9 ef=10 ls=9 lf=10 float=0
                gantt (scale=2):
                  a           |####                |
                  short       |    ######........  |
                  long        |    ##############  |
                  z           |                  ##|
                mermaid:
                  graph LR
                      a["a (2)"] --> short["short (3)"]
                      a["a (2)"] ==> long["long (7)"]
                      short["short (3)"] --> z["z (1)"]
                      long["long (7)"] ==> z["z (1)"]
                """;
        assertEquals(expected, Report.render(cpm));
    }
}
