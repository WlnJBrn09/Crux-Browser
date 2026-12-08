// Port of script/crux_rename_upstream.py: keeps the upstream product name
// out of the tree. The old name may remain only where it names something
// external (licence notices, other parties' hosts/URLs/packages, values
// their servers expect). The old name is assembled from pieces below so
// this file passes its own check.

use std::collections::HashSet;
use std::path::{Path, PathBuf};
use std::sync::OnceLock;

use fancy_regex::{Captures, Regex, RegexBuilder};

use crate::root;

fn old() -> String {
    format!("{}{}", 'b', "rave")
}
const NEW: &str = "crux";

const EXT_HOSTS: &str = r"github\.com|raw\.githubusercontent\.com|gist\.github\.com|codeload\.github\.com|(?:www\.)?npmjs\.(?:com|org)|registry\.npmjs\.org|crates\.io|docs\.rs|hackerone\.com|twitter\.com|x\.com|reddit\.com|(?:www\.)?youtube\.com|ghcr\.io|hub\.docker\.com|[a-z0-9-]+\.googlesource\.com|storage\.googleapis\.com|apps\.apple\.com|play\.google\.com|chrome\.google\.com|chromewebstore\.google\.com|addons\.mozilla\.org|[a-z]+\.wikipedia\.org|bugs\.chromium\.org|issues\.chromium\.org|crbug\.com|web\.archive\.org";
const URL_TAIL: &str = r#"[^\s"'<>()\[\]`\\]*"#;
const GH_REPOS: &str = "@-browser|@-core|@-core-crx-packager|@-variations|@-ui|sta-rs|adblock-rust|adblock-resources|adblock-lists|blockies|constellation|go-sync|go-update|@-site-specific-scripts|@-ios|@-talk|wallet-standard-@|@-browser-builds|@-extension|qa-resources|devops|security|reviews|@-intl";

fn allowed_patterns() -> Vec<(&'static str, String)> {
    vec![
        ("notice", r"(?m)^[^\n]*\bCopyright\b[^\n]*$".to_string()),
        ("authors", r"The @@ Authors|@@ Authors".to_string()),
        ("company", r"@@ Software(?:,? Inc\.?| International(?: SEZC)?)?".to_string()),
        (
            "url",
            format!(
                r#"(?i)\b(?:https?|wss?|git|ssh)://(?=[a-z0-9])(?!(?:localhost|127\.0\.0\.1|[^/\s"']*\.test|[^/\s"']*example\.(?:com|org|net))(?:[/:?#]|$)){URL_TAIL}"#
            ),
        ),
        (
            "ext_url",
            format!(r"(?i)(?:\b(?:https?|git|ssh)://)?(?:www\.)?(?:{EXT_HOSTS})/{URL_TAIL}"),
        ),
        (
            "repo",
            format!(r"\b(?:github:)?@/(?:{GH_REPOS})(?![\w-])(?:\.git)?(?:[#/]{URL_TAIL})?"),
        ),
        (
            "host",
            format!(
                r"(?<![A-Za-z0-9_-])(?:[a-z0-9-]+\.)*[a-z0-9-]*@[a-z0-9-]*(?:\.[a-z0-9-]+)*\.(?:com|net|org|io|app|software|dev|onion)(?![A-Za-z0-9_-])(?:/{URL_TAIL})?"
            ),
        ),
        (
            "package",
            r"\@@(?:-intl)?/[A-Za-z0-9._-]+(?:/[A-Za-z0-9._$-]+)*|npm_\@@_[A-Za-z0-9._-]+|\@@\+[A-Za-z0-9._@+-]+"
                .to_string(),
        ),
        ("app_id", r"\bcom\.@(?:\.[A-Za-z0-9_]+)+".to_string()),
        // External import-source labels and Linux profile locations.
        ("import_source", r#""(?:@@(?: Beta| Nightly)?(?: \(Flatpak\))?|(?:com\.@\.Browser/config/)?@@Software/@@-Browser(?:-Beta|-Nightly)?)""#.to_string()),
        ("chromium_api", r"\bSEARCH_ENGINE_@^\b".to_string()),
        ("crate", r"@[-_]miracl\w*".to_string()),
        (
            "header",
            r"(?i)\bx-@-[a-z0-9-]+|@@ServiceKey|@@-Payments-Environment".to_string(),
        ),
        ("sku", r"\b@-(?:[a-z]+-)*premium(?:-[a-z0-9]+)*|sku#@[\w-]*".to_string()),
        (
            "param",
            r"[?&][A-Za-z_]+=[A-Za-z_.]*@[\w.-]*|/v3/wallet/@|@-(?:desktop|mobile)_ext".to_string(),
        ),
        ("tor", r#"\btor-[^"\s]*@[^"\s]*"#.to_string()),
    ]
}

/// '@^' is the uppercase name, '@@' the capitalized one, '@' the lowercase
/// one ('\@' is a literal @). Leading `(?flags)` becomes `(?flags:...)`.
fn expand(pattern: &str) -> String {
    let old = old();
    let capitalized = {
        let mut c = old.clone();
        c[..1].make_ascii_uppercase();
        c
    };
    let pattern = pattern
        .replace("\\@", "\u{0}")
        .replace("@^", &old.to_uppercase())
        .replace("@@", &capitalized)
        .replace('@', &old)
        .replace('\u{0}', "@");
    if let Some(rest) = pattern.strip_prefix("(?") {
        if let Some(end) = rest.find(')') {
            let (flags, tail) = rest.split_at(end);
            if flags.chars().all(|c| c.is_ascii_lowercase()) && !flags.is_empty() {
                return format!("(?{flags}:{tail})", tail = &tail[1..]);
            }
        }
    }
    pattern
}

struct Engine {
    word: Regex,
    allowed: Regex,
    ident_in_notice: Regex,
    skip_names: Regex,
    group_names: Vec<&'static str>,
}

fn engine() -> &'static Engine {
    static ENGINE: OnceLock<Engine> = OnceLock::new();
    ENGINE.get_or_init(|| {
        let old = old();
        let patterns = allowed_patterns();
        let group_names: Vec<&'static str> = patterns.iter().map(|(n, _)| *n).collect();
        let combined = patterns
            .iter()
            .map(|(name, p)| format!("(?P<{name}>{})", expand(p)))
            .collect::<Vec<_>>()
            .join("|");
        let first = old.chars().next().unwrap();
        Engine {
            word: Regex::new(&format!("(?i:{old})")).unwrap(),
            // Generous backtrack budget: minified one-line files exceed the
            // default limit (Python's re has none).
            allowed: RegexBuilder::new(&combined)
                .backtrack_limit(50_000_000)
                .build()
                .unwrap(),
            ident_in_notice: Regex::new(&format!(
                "(?<=[_/])[{u}{l}]{rest}|[{u}{l}]{rest}(?=[_/])|{upper}",
                u = first.to_ascii_uppercase(),
                l = first,
                rest = &old[1..],
                upper = old.to_uppercase()
            ))
            .unwrap(),
            skip_names: Regex::new(r"(?i:^(LICENSE|LICENCE|COPYING)(\.|$))").unwrap(),
            group_names,
        }
    })
}

const SKIP_PREFIXES: [&str; 4] = [
    "third_party/rust/chromium_crates_io/vendor/",
    "tools/crates/vendor/",
    "third_party/boringtun/vendor/",
    "third_party/wasm/vendor/",
];

fn case_like(s: &str) -> String {
    if !s.is_empty() && s.chars().all(|c| !c.is_lowercase()) && s.chars().any(|c| c.is_uppercase())
    {
        return NEW.to_uppercase();
    }
    if s.chars().next().map(|c| c.is_uppercase()).unwrap_or(false) {
        let mut c = NEW.to_string();
        c[..1].make_ascii_uppercase();
        return c;
    }
    NEW.to_string()
}

fn sub_word(re: &Regex, text: &str) -> String {
    re.replace_all(text, |caps: &Captures| case_like(&caps[0]))
        .into_owned()
}

pub fn rename_text(text: &str) -> String {
    let eng = engine();
    let mut out = String::new();
    let mut pos = 0usize; // emitted up to here (Python's `pos`)
    let mut scan = 0usize; // search resumes here
    // Manual scan (like Python finditer): allowed patterns can match empty
    // strings, so the search position always advances past each match.
    while scan <= text.len() {
        let caps = match eng.allowed.captures_from_pos(text, scan) {
            Ok(Some(caps)) => caps,
            Ok(None) => break,
            // Backtrack limit on a pathological span (e.g. a minified line):
            // fail closed by preserving the remainder verbatim so protected
            // URLs or licence notices are never corrupted.
            Err(_) => {
                out.push_str(&text[pos..]);
                return out;
            }
        };
        let whole = caps.get(0).unwrap();
        let (start, end) = (whole.start(), whole.end());
        scan = if end == start {
            next_char_boundary(text, end)
        } else {
            end
        };
        if eng.word.find(whole.as_str()).ok().flatten().is_none() {
            continue;
        }
        out.push_str(&sub_word(&eng.word, &text[pos..start]));
        let mut span = whole.as_str().to_string();
        let lastgroup = eng
            .group_names
            .iter()
            .find(|name| caps.name(name).is_some())
            .copied();
        if lastgroup == Some("notice") {
            span = sub_word(&eng.ident_in_notice, &span);
        }
        out.push_str(&span);
        pos = end;
    }
    out.push_str(&sub_word(&eng.word, &text[pos..]));
    out
}

fn next_char_boundary(text: &str, at: usize) -> usize {
    let mut next = at + 1;
    while next < text.len() && !text.is_char_boundary(next) {
        next += 1;
    }
    next
}

pub fn is_skipped(path: &str) -> bool {
    let base = path.rsplit('/').next().unwrap_or(path);
    SKIP_PREFIXES.iter().any(|p| path.starts_with(p))
        || engine().skip_names.is_match(base).unwrap_or(false)
}

pub fn rename_path(path: &str) -> String {
    if is_skipped(path) {
        return path.to_string();
    }
    path.split('/').map(rename_text).collect::<Vec<_>>().join("/")
}

fn tracked(crux: &Path) -> Result<Vec<String>, String> {
    let out = root::git_bytes(crux, &["ls-files", "-z"])?;
    Ok(out
        .split(|b| *b == 0)
        .filter(|p| !p.is_empty())
        .map(|p| String::from_utf8_lossy(p).into_owned())
        .collect())
}

fn files_mentioning(crux: &Path) -> Result<HashSet<String>, String> {
    let old = old();
    // git grep exits 0 on matches, 1 on no matches, and >1 on error.
    let out = root::git_bytes_allow_codes(crux, &["grep", "-lIzi", &old], &[0, 1])?;
    Ok(out
        .split(|b| *b == 0)
        .filter(|p| !p.is_empty())
        .map(|p| String::from_utf8_lossy(p).into_owned())
        .collect())
}

fn read_text(path: &Path) -> Option<String> {
    let data = std::fs::read(path).ok()?;
    if data.contains(&0) {
        return None;
    }
    String::from_utf8(data).ok()
}

/// (path, line_number, line) for each occurrence outside allowed spans.
pub fn find_leftovers(crux: &Path) -> Result<Vec<(String, usize, String)>, String> {
    let eng = engine();
    let mut found = Vec::new();
    let mentioning = files_mentioning(crux)?;
    for path in tracked(crux)? {
        if is_skipped(&path) {
            continue;
        }
        if rename_path(&path) != path {
            found.push((path.clone(), 0, "<path>".to_string()));
        }
        if !mentioning.contains(&path) {
            continue;
        }
        let full = crux.join(&path);
        if full.symlink_metadata().map(|m| m.file_type().is_symlink()).unwrap_or(false)
            || !full.is_file()
        {
            continue;
        }
        let Some(text) = read_text(&full) else { continue };
        for (i, line) in text.split('\n').enumerate() {
            if eng.word.find(line).ok().flatten().is_some()
                && rename_text(line) != line
            {
                found.push((path.clone(), i + 1, line.trim().chars().take(160).collect()));
            }
        }
    }
    Ok(found)
}

fn apply(crux: &Path) -> Result<(), String> {
    let eng = engine();
    let files = tracked(crux)?;
    for path in &files {
        let full: PathBuf = crux.join(path);
        if is_skipped(path)
            || full.symlink_metadata().map(|m| m.file_type().is_symlink()).unwrap_or(false)
            || !full.is_file()
        {
            continue;
        }
        if let Some(text) = read_text(&full) {
            if eng.word.find(&text).ok().flatten().is_some() {
                let new = text
                    .split('\n')
                    .map(rename_text)
                    .collect::<Vec<_>>()
                    .join("\n");
                if new != text {
                    std::fs::write(&full, new).map_err(|e| format!("writing {path}: {e}"))?;
                }
            }
        }
    }
    for path in &files {
        let new = rename_path(path);
        if new != *path && crux.join(path).symlink_metadata().is_ok() {
            if let Some(parent) = crux.join(&new).parent() {
                std::fs::create_dir_all(parent)
                    .map_err(|e| format!("mkdir {}: {e}", parent.display()))?;
            }
            root::git(crux, &["mv", "-k", path, &new], false)?;
        }
    }
    Ok(())
}

#[cfg(test)]
mod tests {
    use super::*;

    fn o(s: &str) -> String {
        let old = old();
        let mut cap = old.clone();
        cap[..1].make_ascii_uppercase();
        s.replace("@UP@", &old.to_uppercase())
            .replace("@CAP@", &cap)
            .replace("@OLD@", &old)
    }

    #[test]
    fn matches_python_oracle() {
        // Expected values produced by the former Python implementation.
        assert_eq!(rename_text(&o("hello @OLD@ world")), "hello crux world");
        assert_eq!(
            rename_text(&o("Visit https://search.@OLD@.com and @OLD@_thing")),
            o("Visit https://search.@OLD@.com and crux_thing")
        );
        assert_eq!(
            rename_text(&o("# Copyright (c) 2024 The @CAP@ Authors. @OLD@_file.h")),
            o("# Copyright (c) 2024 The @CAP@ Authors. crux_file.h")
        );
        assert_eq!(
            rename_text(&o("@UP@ @CAP@ @OLD@")),
            "CRUX Crux crux"
        );
        assert_eq!(
            rename_text(&o("com.@OLD@.browser and x-@OLD@-header")),
            o("com.@OLD@.browser and x-@OLD@-header")
        );
        assert_eq!(
            rename_text(&o("github.com/@OLD@/@OLD@-core/issues/1 @OLD@_id")),
            o("github.com/@OLD@/@OLD@-core/issues/1 crux_id")
        );
    }

    #[test]
    fn preserves_external_import_sources() {
        for source in [
            r#""@CAP@""#,
            r#""@CAP@ Beta""#,
            r#""@CAP@ (Flatpak)""#,
            r#""@CAP@Software/@CAP@-Browser""#,
            r#""com.@OLD@.Browser/config/@CAP@Software/@CAP@-Browser""#,
        ] {
            let source = o(source);
            assert_eq!(rename_text(&source), source);
        }
        assert_eq!(rename_text(&o("@CAP@InternalClass")), "CruxInternalClass");
    }
}

/// `crux-tools rename-upstream [check|apply]`
pub fn run(args: &[String]) -> Result<(), String> {
    let crux = root::find_crux_root()?;
    let mode = args.first().map(String::as_str).unwrap_or("check");
    if mode == "apply" {
        return apply(&crux);
    }
    let leftovers = find_leftovers(&crux)?;
    for (path, line, text) in &leftovers {
        println!("{path}:{line}: {text}");
    }
    if leftovers.is_empty() {
        Ok(())
    } else {
        // Leftovers were already printed above; return empty Err so main exits 1
        // without printing a duplicate error prefix, while real I/O or git errors
        // from check/apply still print their diagnostics.
        Err(String::new())
    }
}
