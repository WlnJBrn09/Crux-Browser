// Port of resources/crux_allowlist.py: merge two resource allowlists,
// deduplicating resource ids (first two whitespace tokens of each line).

use std::collections::HashSet;
use std::path::Path;

pub fn merge(repack: &Path, crux: &Path, output: &Path) -> Result<(), String> {
    if !repack.exists() {
        println!("Repack allowlist not found: {}", repack.display());
        return Err("repack allowlist not found".into());
    }
    if !crux.exists() {
        println!("Crux allowlist not found: {}", crux.display());
        return Err("crux allowlist not found".into());
    }
    let mut unique: HashSet<String> = HashSet::new();
    for path in [repack, crux] {
        let text = std::fs::read_to_string(path)
            .map_err(|e| format!("reading {}: {e}", path.display()))?;
        for line in text.lines() {
            for token in line.split_whitespace().take(2) {
                unique.insert(token.to_string());
            }
        }
    }
    let mut ids: Vec<&String> = unique.iter().collect();
    ids.sort();
    let mut rendered = String::new();
    for id in ids {
        rendered.push_str(id);
        rendered.push('\n');
    }
    // Python removed any existing output first; write is equivalent here.
    std::fs::write(output, rendered).map_err(|e| format!("writing {}: {e}", output.display()))
}

/// `crux-tools allowlist --repack_allowlist F --crux_allowlist F --output F`
pub fn run(args: &[String]) -> Result<(), String> {
    let (mut repack, mut crux, mut output) = (None, None, None);
    let mut it = args.iter();
    while let Some(arg) = it.next() {
        let slot = match arg.as_str() {
            "--repack_allowlist" => &mut repack,
            "--crux_allowlist" => &mut crux,
            "--output" => &mut output,
            other => return Err(format!("unknown argument: {other}")),
        };
        *slot = Some(it.next().ok_or(format!("{arg} needs a value"))?.clone());
    }
    merge(
        Path::new(repack.as_deref().ok_or("--repack_allowlist is required")?),
        Path::new(crux.as_deref().ok_or("--crux_allowlist is required")?),
        Path::new(output.as_deref().ok_or("--output is required")?),
    )
}
