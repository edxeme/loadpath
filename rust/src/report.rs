//! TSV loading and cross-port report rendering.

use crate::{fmt_number, Cpm, CpmError};

/// Parses a TSV schedule. Blank lines and `#` comments are skipped;
/// `expect_*` annotations (test-suite concerns) are ignored so fixture
/// files double as CLI input.
pub fn load_tsv(text: &str) -> Result<Cpm, CpmError> {
    let mut cpm = Cpm::new();
    for line in text
        .lines()
        .filter(|l| !l.is_empty() && !l.starts_with('#'))
    {
        if line.starts_with("expect_") {
            continue;
        }
        let parts: Vec<&str> = line.split('\t').collect();
        match parts[0] {
            "task" => {
                let duration = parts[2]
                    .parse()
                    .map_err(|_| CpmError::BadLine(line.to_string()))?;
                cpm.add_task(parts[1], duration)?;
            }
            "edge" => {
                cpm.add_dependency(parts[1], parts[2])?;
            }
            _ => return Err(CpmError::BadLine(line.to_string())),
        }
    }
    Ok(cpm)
}

/// Renders a full analysis report: makespan, every critical path, the
/// schedule table, and the Mermaid diagram. Byte-identical across ports.
pub fn render(cpm: &Cpm) -> Result<String, CpmError> {
    let rows = cpm.schedule()?;
    let mut out = String::new();
    out.push_str(&format!("tasks: {}\n", rows.len()));
    out.push_str(&format!("makespan: {}\n", fmt_number(cpm.makespan()?)));
    let paths = cpm.critical_paths()?;
    out.push_str(&format!("critical paths: {}\n", paths.len()));
    for path in &paths {
        out.push_str("  ");
        out.push_str(&path.join(" -> "));
        out.push('\n');
    }
    out.push_str("schedule:\n");
    for row in &rows {
        out.push_str(&format!(
            "  {:<12}es={} ef={} ls={} lf={} float={}\n",
            row.name,
            fmt_number(row.early_start),
            fmt_number(row.early_finish),
            fmt_number(row.late_start),
            fmt_number(row.late_finish),
            fmt_number(row.total_float),
        ));
    }
    out.push_str("gantt (scale=2):\n");
    for line in cpm.to_gantt(2)?.lines() {
        if !line.is_empty() {
            out.push_str("  ");
            out.push_str(line);
            out.push('\n');
        }
    }
    out.push_str("mermaid:\n");
    for line in cpm.to_mermaid()?.lines() {
        if !line.is_empty() {
            out.push_str("  ");
            out.push_str(line);
            out.push('\n');
        }
    }
    Ok(out)
}

#[cfg(test)]
mod tests {
    use super::*;

    const GOLDEN: &str = r#"tasks: 4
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
"#;

    #[test]
    fn report_matches_the_cross_port_golden() {
        let text = std::fs::read_to_string(concat!(
            env!("CARGO_MANIFEST_DIR"),
            "/../fixtures/cases/parallel-branches.tsv"
        ))
        .unwrap();
        let cpm = load_tsv(&text).unwrap();
        assert_eq!(render(&cpm).unwrap(), GOLDEN);
    }

    #[test]
    fn bad_lines_are_rejected() {
        let err = load_tsv("task\ta\t1\nbogus line\n").unwrap_err();
        assert_eq!(err, CpmError::BadLine("bogus line".into()));
    }

    #[test]
    fn dot_marks_binding_critical_edges_as_bold() {
        let text = std::fs::read_to_string(concat!(
            env!("CARGO_MANIFEST_DIR"),
            "/../fixtures/cases/parallel-branches.tsv"
        ))
        .unwrap();
        let cpm = load_tsv(&text).unwrap();
        let expected = r#"digraph loadpath {
  rankdir=LR;
  a [label="a (2)"];
  short [label="short (3)"];
  long [label="long (7)"];
  z [label="z (1)"];
  a -> short;
  a -> long [style=bold];
  short -> z;
  long -> z [style=bold];
}
"#;
        assert_eq!(cpm.to_dot().unwrap(), expected);
    }

    #[test]
    fn gantt_draws_work_bars_and_float_dots() {
        let text = std::fs::read_to_string(concat!(
            env!("CARGO_MANIFEST_DIR"),
            "/../fixtures/cases/parallel-branches.tsv"
        ))
        .unwrap();
        let cpm = load_tsv(&text).unwrap();
        let expected = "a           |####                |\n\
            short       |    ######........  |\n\
            long        |    ##############  |\n\
            z           |                  ##|\n";
        assert_eq!(cpm.to_gantt(2).unwrap(), expected);
    }
}
