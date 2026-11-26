use loadpath::{fmt_number, generate_random_dag, load_tsv, render};
use std::env;
use std::fs;
use std::time::Instant;

fn main() {
    let args: Vec<String> = env::args().collect();
    if args.len() >= 2 && args[1] == "bench" {
        if args.len() != 5 {
            eprintln!("usage: loadpath bench <tasks> <fanout> <seed>");
            std::process::exit(2);
        }
        let tasks: usize = args[2].parse().unwrap_or_else(|err| {
            eprintln!("loadpath: {err}");
            std::process::exit(2);
        });
        let fanout: usize = args[3].parse().unwrap_or_else(|err| {
            eprintln!("loadpath: {err}");
            std::process::exit(2);
        });
        let seed: u64 = args[4].parse().unwrap_or_else(|err| {
            eprintln!("loadpath: {err}");
            std::process::exit(2);
        });
        bench(tasks, fanout, seed);
        return;
    }
    if args.len() != 2 {
        eprintln!("usage: loadpath <schedule.tsv>");
        std::process::exit(2);
    }
    let text = fs::read_to_string(&args[1]).unwrap_or_else(|err| {
        eprintln!("loadpath: {err}");
        std::process::exit(1);
    });
    match load_tsv(&text).and_then(|cpm| render(&cpm)) {
        Ok(report) => print!("{report}"),
        Err(err) => {
            eprintln!("loadpath: {err}");
            std::process::exit(1);
        }
    }
}

fn bench(task_count: usize, fanout: usize, seed: u64) {
    let dag = generate_random_dag(task_count, fanout, seed).unwrap_or_else(|err| {
        eprintln!("loadpath: {err}");
        std::process::exit(1);
    });
    let mut best = f64::INFINITY;
    for _ in 0..5 {
        let start = Instant::now();
        let _ = dag.schedule().and_then(|_| dag.critical_paths());
        best = best.min(start.elapsed().as_secs_f64() * 1000.0);
    }
    println!("tasks: {task_count}");
    println!("fanout: {fanout}");
    println!("seed: {seed}");
    println!("makespan: {}", fmt_number(dag.makespan().unwrap_or(0.0)));
    println!("min of 5 runs: {best:.3} ms");
}
