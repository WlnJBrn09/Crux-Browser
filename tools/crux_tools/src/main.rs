// Crux host tools (Rust ports of the former Python CLIs).
//
//   crux-tools verify [-v]                      defaults/branding suite
//   crux-tools version gen|update ...           chrome/VERSION stamping
//   crux-tools rename-upstream [check|apply]    upstream-name guard
//   crux-tools prune-platforms --out-dir D      Arch-only tree pruning
//   crux-tools allowlist --repack_allowlist F --crux_allowlist F --output F

mod allowlist;
mod prune;
mod rename;
mod root;
mod verify;
mod version;

fn main() {
    let args: Vec<String> = std::env::args().skip(1).collect();
    let (cmd, rest) = match args.split_first() {
        Some((c, r)) => (c.as_str(), r),
        None => {
            eprintln!("usage: crux-tools <verify|version|rename-upstream|prune-platforms|allowlist> ...");
            std::process::exit(2);
        }
    };
    let result = match cmd {
        "verify" => verify::run(rest),
        "version" => version::run(rest),
        "rename-upstream" => rename::run(rest),
        "prune-platforms" => prune::run(rest),
        "allowlist" => allowlist::run(rest),
        "-h" | "--help" | "help" => {
            println!("usage: crux-tools <verify|version|rename-upstream|prune-platforms|allowlist> ...");
            Ok(())
        }
        other => Err(format!("unknown subcommand: {other}")),
    };
    if let Err(e) = result {
        if cmd != "verify" && cmd != "rename-upstream" {
            eprintln!("error: {e}");
        }
        std::process::exit(1);
    }
}
