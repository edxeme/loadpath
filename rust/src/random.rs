//! Deterministic random DAG generator: an LCG-64 stream drives both task
//! durations and precedence edges, so every port builds the same graph
//! from the same seed.

use crate::{Cpm, CpmError};

struct Lcg(u64);

impl Lcg {
    fn next_u32(&mut self) -> u32 {
        self.0 = self
            .0
            .wrapping_mul(6364136223846793005)
            .wrapping_add(1442695040888963407);
        (self.0 >> 32) as u32
    }

    fn below(&mut self, bound: u32) -> u32 {
        (self.next_u32() as u64 % u64::from(bound)) as u32
    }
}

/// Builds a random DAG with `task_count` tasks and `fanout` predecessors
/// per task (capped by availability). Identical seeds produce identical
/// graphs in every port.
pub fn generate_random_dag(task_count: usize, fanout: usize, seed: u64) -> Result<Cpm, CpmError> {
    if task_count == 0 || fanout == 0 {
        return Err(CpmError::BadLine(
            "task count and fanout must be positive".into(),
        ));
    }
    let mut rng = Lcg(seed);
    let mut cpm = Cpm::new();
    for i in 0..task_count {
        let duration = 1 + rng.below(10);
        cpm.add_task(&format!("t{i}"), f64::from(duration))?;
    }
    for i in 1..task_count {
        let mut picked = vec![false; i];
        let mut added = 0;
        while added < fanout.min(i) {
            let pick = rng.below(i as u32) as usize;
            if !picked[pick] {
                picked[pick] = true;
                added += 1;
            }
        }
        for (p, taken) in picked.iter().enumerate() {
            if *taken {
                cpm.add_dependency(&format!("t{p}"), &format!("t{i}"))?;
            }
        }
    }
    Ok(cpm)
}

#[cfg(test)]
mod tests {
    use super::*;
    use crate::fmt_number;

    #[test]
    fn same_seed_builds_the_same_graph() {
        let first = generate_random_dag(200, 2, 42).unwrap();
        let second = generate_random_dag(200, 2, 42).unwrap();
        assert_eq!(first.makespan(), second.makespan());
        assert_eq!(first.critical_paths(), second.critical_paths());
    }

    /// Pinned against the Java and C++ ports: the LCG-64 stream builds the
    /// identical graph everywhere, so the makespan must agree to the digit.
    #[test]
    fn seed_forty_two_matches_the_cross_port_vector() {
        let dag = generate_random_dag(200, 2, 42).unwrap();
        assert_eq!(fmt_number(dag.makespan().unwrap()), "134");
        assert_eq!(dag.critical_paths().unwrap().len(), 2);
    }
}
