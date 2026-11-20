use loadpath::{load_tsv, render};
use std::env;
use std::fs;

fn main() {
    let args: Vec<String> = env::args().collect();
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
