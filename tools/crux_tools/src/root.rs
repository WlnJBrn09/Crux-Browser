// Shared helpers: crux-root discovery and git invocation.

use std::path::{Path, PathBuf};
use std::process::Command;

/// A directory is the crux root when it carries both markers.
fn is_crux_root(dir: &Path) -> bool {
    dir.join("package.json").is_file()
        && dir.join("build/args/crux_defaults.gni").is_file()
}

/// Finds the crux root: `$CRUX_ROOT`, else walking up from the executable,
/// else walking up from the current directory.
pub fn find_crux_root() -> Result<PathBuf, String> {
    if let Ok(root) = std::env::var("CRUX_ROOT") {
        let root = PathBuf::from(root);
        if is_crux_root(&root) {
            return Ok(root);
        }
        return Err(format!("CRUX_ROOT={} is not a crux root", root.display()));
    }
    let mut starts: Vec<PathBuf> = Vec::new();
    if let Ok(exe) = std::env::current_exe() {
        starts.push(exe);
    }
    if let Ok(cwd) = std::env::current_dir() {
        starts.push(cwd);
    }
    for start in starts {
        let mut dir = Some(start.as_path());
        while let Some(d) = dir {
            if is_crux_root(d) {
                return Ok(d.to_path_buf());
            }
            dir = d.parent();
        }
    }
    Err("cannot find crux root (set CRUX_ROOT or run inside src/crux)".into())
}

/// Runs git in `cwd`; Ok(stdout) on exit 0 (or `allow_fail`), Err otherwise.
pub fn git(cwd: &Path, args: &[&str], allow_fail: bool) -> Result<String, String> {
    let out = Command::new("git")
        .args(args)
        .current_dir(cwd)
        .output()
        .map_err(|e| format!("git {}: {e}", args.first().copied().unwrap_or("")))?;
    if !allow_fail && !out.status.success() {
        return Err(format!(
            "git {} failed: {}",
            args.first().copied().unwrap_or(""),
            String::from_utf8_lossy(&out.stderr).trim()
        ));
    }
    Ok(String::from_utf8_lossy(&out.stdout).into_owned())
}

/// Runs git and returns raw stdout bytes (for -z output), failing on non-zero exit.
pub fn git_bytes(cwd: &Path, args: &[&str]) -> Result<Vec<u8>, String> {
    git_bytes_allow_codes(cwd, args, &[0])
}

/// Runs git and returns raw stdout bytes when exit status is in `allowed_codes`.
pub fn git_bytes_allow_codes(
    cwd: &Path,
    args: &[&str],
    allowed_codes: &[i32],
) -> Result<Vec<u8>, String> {
    let out = Command::new("git")
        .args(args)
        .current_dir(cwd)
        .output()
        .map_err(|e| format!("git {}: {e}", args.first().copied().unwrap_or("")))?;
    let code = out.status.code();
    if !code.is_some_and(|c| allowed_codes.contains(&c)) {
        return Err(format!(
            "git {} failed (status {}): {}",
            args.first().copied().unwrap_or(""),
            out.status,
            String::from_utf8_lossy(&out.stderr).trim()
        ));
    }
    Ok(out.stdout)
}

/// Writes `contents` to `path` only when that changes the file.
pub fn write_if_changed(path: &Path, contents: &str) -> Result<(), String> {
    let current = std::fs::read_to_string(path).ok();
    if current.as_deref() != Some(contents) {
        std::fs::write(path, contents)
            .map_err(|e| format!("writing {}: {e}", path.display()))?;
    }
    Ok(())
}
