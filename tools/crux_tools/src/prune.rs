// Port of script/crux_prune_platforms.py: prune crux-core down to what a
// Linux (Arch) desktop build needs. Idempotent; re-run after upstream merges.
// A file is only removed if the Linux build does not use it (GN graph of a
// completed Linux build plus the siso compile-deps log).

use std::collections::HashSet;
use std::path::{Path, PathBuf};
use std::process::Command;
use std::sync::OnceLock;

use regex::Regex;

use crate::root;

struct Patterns {
    exclude: Regex,
    mobile: Regex,
    platform_dirs: Regex,
    platform_files: Regex,
    distro: Regex,
}

fn patterns() -> &'static Patterns {
    static PATTERNS: OnceLock<Patterns> = OnceLock::new();
    PATTERNS.get_or_init(|| Patterns {
        exclude: Regex::new(r"(^|/)(third_party|vendor|node_modules)/|^tools/|^\.").unwrap(),
        mobile: Regex::new(
            r"(^|/)(ios|android|crux-ios)/|^third_party/android_deps/|_(ios|android)(_[a-z_]*test)?\.(h|cc|mm|m|py|gn|gni)$|\.(java|kt|swift|gradle|aidl|xcconfig|storyboard|pbxproj|entitlements)$",
        )
        .unwrap(),
        platform_dirs: Regex::new(
            r"(^|/)(mac|win|cocoa|sparkle|keystone|omaha|mini_installer|gcapi|launcher_support|win_build_output)/|^updater/|^installer/(setup|util|mac)/|^chromium_src/chrome/(updater|installer/(setup|util|mac))/|^chrome/(updater|installer/(setup|util|mac))/",
        )
        .unwrap(),
        platform_files: Regex::new(
            r"_(mac|win|cocoa)(_[a-z_]*test)?\.(h|cc|mm|m|py)$|\.(mm|m|rc|xib|icns|plist|wxs|ps1|bat|cmd|vcxproj)$",
        )
        .unwrap(),
        distro: Regex::new(
            r"^(chromium_src/)?chrome/installer/linux/|^installer/linux/|^chromium_src/chrome/app/resources/manpage\.1\.in$",
        )
        .unwrap(),
    })
}

const EXTRA_FILES: [&str; 2] = ["script/sign_binaries.py", "script/signing_helper.py"];
const DISTRO_TARGETS: [&str; 1] = ["//chrome/installer/linux"];

/// Whether `path` (crux-relative, or a Chromium patch target) is prunable.
pub fn is_candidate(path: &str) -> bool {
    // Cargo checksums every file of a vendored crate; removing one breaks it.
    if path.contains("/vendor/") {
        return false;
    }
    let p = patterns();
    if p.mobile.is_match(path) {
        return true;
    }
    if p.exclude.is_match(path) {
        return false;
    }
    EXTRA_FILES.contains(&path)
        || p.platform_dirs.is_match(path)
        || p.platform_files.is_match(path)
        || p.distro.is_match(path)
}

/// The Chromium path a `.patch` file touches, from its first diff line.
pub fn patch_target(patch_path: &Path) -> Option<String> {
    let text = std::fs::read_to_string(patch_path).unwrap_or_default();
    let first = text.lines().next()?;
    let re = Regex::new(r"^diff --git a/(\S+)").unwrap();
    re.captures(first).map(|c| c[1].to_string())
}

fn is_distro_path(p: &str) -> bool {
    let rel = p.strip_prefix("crux/").unwrap_or(p);
    patterns().distro.is_match(rel)
}

/// Paths (relative to src/) the Linux build reads.
fn linux_used_files(src: &Path, out_dir_rel: &str) -> Result<HashSet<String>, String> {
    let mut used: HashSet<String> = HashSet::new();
    let gn = src.join("buildtools/linux64/gn");
    for what in ["sources", "inputs", "public"] {
        let out = Command::new(&gn)
            .args(["desc", out_dir_rel, "//*", what, "--format=json"])
            .current_dir(src)
            .output()
            .map_err(|e| format!("gn desc: {e}"))?;
        if !out.status.success() {
            return Err(format!(
                "gn desc {what} failed: {}",
                String::from_utf8_lossy(&out.stderr).trim()
            ));
        }
        let parsed: serde_json::Value = serde_json::from_slice(&out.stdout)
            .map_err(|e| format!("gn desc {what} JSON: {e}"))?;
        if let Some(obj) = parsed.as_object() {
            for (label, info) in obj {
                if DISTRO_TARGETS.iter().any(|t| label.starts_with(t)) {
                    continue;
                }
                if let Some(files) = info.get(what).and_then(|v| v.as_array()) {
                    for f in files {
                        if let Some(f) = f.as_str() {
                            if let Some(rel) = f.strip_prefix("//") {
                                used.insert(rel.to_string());
                            }
                        }
                    }
                }
            }
        }
    }
    // Every BUILD.gn/.gni GN loaded for this Linux config (imports included).
    let ninja_d = src.join(out_dir_rel).join("build.ninja.d");
    let ninja_text = std::fs::read_to_string(&ninja_d)
        .map_err(|e| format!("reading {}: {e}", ninja_d.display()))?;
    for tok in ninja_text.split_whitespace() {
        if let Some(rel) = tok.strip_prefix("../../") {
            used.insert(normalize(rel));
        }
    }
    let siso = src.join("third_party/siso/cipd/siso");
    let deps = Command::new(&siso)
        .args(["query", "deps", "-C", out_dir_rel])
        .current_dir(src)
        .output()
        .map_err(|e| format!("siso query deps: {e}"))?;
    let deps_text = String::from_utf8_lossy(&deps.stdout);
    let mut n = 0usize;
    for line in deps_text.lines() {
        let line = line.trim();
        if let Some(rel) = line.strip_prefix("../../") {
            used.insert(normalize(rel));
            n += 1;
        }
    }
    if n == 0 {
        return Err(format!("error: no compile deps in {out_dir_rel}; build it first"));
    }
    // The deb/rpm installer is removed as a unit; GN loading it does not
    // protect it.
    Ok(used.into_iter().filter(|p| !is_distro_path(p)).collect())
}

/// os.path.normpath for forward-slash relative paths.
fn normalize(path: &str) -> String {
    let mut parts: Vec<&str> = Vec::new();
    for part in path.split('/') {
        match part {
            "" | "." => {}
            ".." => {
                parts.pop();
            }
            other => parts.push(other),
        }
    }
    parts.join("/")
}

/// Generated `.gni` files that are untracked in git and created by build
/// hooks (`crux-tools version gen`, etc.), so `drop_dangling_imports` must
/// never strip their imports even on a fresh checkout.
const GENERATED_GNI_FILES: [&str; 1] = ["build/version.gni"];

/// Removes import("//crux/...") lines whose target no longer exists.
fn drop_dangling_imports(crux: &Path) -> Result<(), String> {
    let imp = Regex::new(r#"(?m)^[ \t]*import\("//crux/([^"]+)"\)[ \t]*\n"#).unwrap();
    let listing = root::git(crux, &["ls-files", "*.gn", "*.gni"], false)?;
    for path in listing.lines() {
        let full = crux.join(path);
        if !full.exists() {
            continue;
        }
        let content =
            std::fs::read_to_string(&full).map_err(|e| format!("reading {path}: {e}"))?;
        let new = imp.replace_all(&content, |caps: &regex::Captures| {
            let target = &caps[1];
            if GENERATED_GNI_FILES.contains(&target) || crux.join(target).exists() {
                caps[0].to_string()
            } else {
                String::new()
            }
        });
        if new != content {
            std::fs::write(&full, new.as_ref()).map_err(|e| format!("writing {path}: {e}"))?;
            println!("  dropped dangling import(s) in {path}");
        }
    }
    Ok(())
}

/// `crux-tools prune-platforms --out-dir <dir> [--apply]`
pub fn run(args: &[String]) -> Result<(), String> {
    let mut out_dir: Option<String> = None;
    let mut apply = false;
    let mut it = args.iter();
    while let Some(arg) = it.next() {
        match arg.as_str() {
            "--out-dir" => out_dir = Some(it.next().ok_or("--out-dir needs a value")?.clone()),
            "--apply" => apply = true,
            other => return Err(format!("unknown argument: {other}")),
        }
    }
    let out_dir = out_dir.ok_or("--out-dir is required")?;
    let crux = root::find_crux_root()?;
    let src = crux.parent().ok_or("crux root has no parent")?.to_path_buf();
    let out_abs = std::path::absolute(Path::new(&out_dir))
        .map_err(|e| format!("--out-dir {out_dir}: {e}"))?;
    let out_rel = out_abs
        .strip_prefix(&src)
        .map(|p| p.to_string_lossy().into_owned())
        .unwrap_or_else(|_| out_dir.clone());

    let used = linux_used_files(&src, &out_rel)?;
    let mut remove: Vec<String> = Vec::new();
    let mut kept: Vec<String> = Vec::new();
    let listing = root::git(&crux, &["ls-files"], false)?;
    for path in listing.lines() {
        if path.starts_with("patches/") || !is_candidate(path) {
            continue;
        }
        if used.contains(&format!("crux/{path}")) {
            kept.push(path.to_string());
        } else {
            remove.push(path.to_string());
        }
    }

    // GN never lists BUILD.gn/.gni/DEPS as sources; keep them wherever a file
    // in the same directory is still used by Linux.
    let kept_dirs: HashSet<String> = kept
        .iter()
        .map(|k| k.rsplit_once('/').map(|(d, _)| d.to_string()).unwrap_or_default())
        .collect();
    let build_file = Regex::new(r"(^|/)(BUILD\.gn|DEPS|[^/]+\.gni)$").unwrap();
    let mut i = 0;
    while i < remove.len() {
        let dir = remove[i]
            .rsplit_once('/')
            .map(|(d, _)| d.to_string())
            .unwrap_or_default();
        if build_file.is_match(&remove[i]) && kept_dirs.contains(dir.as_str()) {
            let path = remove.remove(i);
            kept.push(format!("{path} (build file of a used directory)"));
        } else {
            i += 1;
        }
    }

    let mut revert_upstream: Vec<String> = Vec::new();
    let mut stale_patchinfo: Vec<PathBuf> = Vec::new();
    let patches_dir = crux.join("patches");
    let mut names: Vec<String> = std::fs::read_dir(&patches_dir)
        .map_err(|e| format!("reading {}: {e}", patches_dir.display()))?
        .filter_map(|e| e.ok().map(|e| e.file_name().to_string_lossy().into_owned()))
        .collect();
    names.sort();
    for name in names {
        if !name.ends_with(".patch") {
            continue;
        }
        let Some(target) = patch_target(&patches_dir.join(&name)) else {
            continue;
        };
        if !is_candidate(&target) {
            continue;
        }
        if used.contains(&target) {
            kept.push(format!("patches/{name} ({target})"));
            continue;
        }
        remove.push(format!("patches/{name}"));
        let info = patches_dir.join(format!("{}.patchinfo", &name[..name.len() - 6]));
        if info.exists() {
            stale_patchinfo.push(info); // generated by apply_patches, untracked
        }
        revert_upstream.push(target);
    }

    println!(
        "remove {} files ({} upstream files to un-patch); keep {} used by the Linux build",
        remove.len(),
        revert_upstream.len(),
        kept.len()
    );
    for k in &kept {
        println!("  keep (used on Linux): {k}");
    }
    if !apply {
        for r in &remove {
            println!("  would remove: {r}");
        }
        return Ok(());
    }

    for chunk in remove.chunks(500) {
        let mut argv: Vec<&str> = vec!["rm", "-q", "-f", "--"];
        argv.extend(chunk.iter().map(String::as_str));
        root::git(&crux, &argv, false)?;
    }
    drop_dangling_imports(&crux)?;
    for info in stale_patchinfo {
        std::fs::remove_file(&info).map_err(|e| format!("removing {}: {e}", info.display()))?;
    }
    // Restore the un-patched upstream files so the Chromium tree matches the
    // remaining patch set.
    for target in revert_upstream {
        let tracked = Command::new("git")
            .args(["ls-files", "--error-unmatch", &target])
            .current_dir(&src)
            .output()
            .map(|o| o.status.success())
            .unwrap_or(false);
        if tracked {
            root::git(&src, &["checkout", "--", &target], false)?;
        } else if src.join(&target).exists() {
            std::fs::remove_file(src.join(&target))
                .map_err(|e| format!("removing {target}: {e}"))?;
        }
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn candidates_match_python_rules() {
        assert!(is_candidate("browser/foo_mac.cc"));
        assert!(is_candidate("android/java/Foo.java"));
        assert!(is_candidate("third_party/android_deps/libs/x.jar"));
        assert!(!is_candidate("browser/foo_linux.cc"));
        assert!(!is_candidate("third_party/foo/foo_mac.cc"));
        assert!(!is_candidate("components/x/vendor/crate/foo_android.rs"));
        assert!(!is_candidate("tools/cr/foo_win.py"));
    }
}
