// Rust port of script/crux_license_helper.py, importable from Python under
// the same module name. Used by //tools/licenses/licenses.py.

mod data;

use std::collections::HashSet;
use std::path::{Path, PathBuf};
use std::process::Command;
use std::sync::{Mutex, OnceLock};

use pyo3::exceptions::PyValueError;
use pyo3::prelude::*;
use pyo3::types::{PyAny, PyDict, PyList, PySet, PyTuple};

fn repository_root() -> &'static Mutex<Option<String>> {
    static ROOT: OnceLock<Mutex<Option<String>>> = OnceLock::new();
    ROOT.get_or_init(|| Mutex::new(None))
}

fn script_path(py: Python<'_>) -> Option<PathBuf> {
    let module = py.import("crux_license_helper").ok()?;
    let file: String = module.getattr("__file__").ok()?.extract().ok()?;
    Path::new(&file).parent().map(|p| p.to_path_buf())
}

fn join(parts: &[&str]) -> String {
    parts.join("/")
}

/// Transitive (non-direct) vendored deps of a Rust workspace, as
/// `<workspace>/vendor/<dep>` paths. The `members` field in `[workspace]`
/// is an array of directories, hence inspecting each member's Cargo.toml.
fn get_rust_workspace_transitive_deps(root: &str, workspace: &str) -> PyResult<Vec<String>> {
    let ws_abs = Path::new(root).join(workspace);
    let parse_toml = |path: &Path| -> PyResult<toml::Table> {
        let text = std::fs::read_to_string(path).map_err(|e| {
            pyo3::exceptions::PyOSError::new_err(format!("reading {}: {e}", path.display()))
        })?;
        text.parse::<toml::Table>()
            .map_err(|e| PyValueError::new_err(format!("parsing {}: {e}", path.display())))
    };
    let ws_toml = parse_toml(&ws_abs.join("Cargo.toml"))?;
    let members: Vec<String> = ws_toml["workspace"]["members"]
        .as_array()
        .map(|a| {
            a.iter()
                .filter_map(|v| v.as_str().map(str::to_string))
                .collect()
        })
        .unwrap_or_default();

    let mut direct: HashSet<String> = HashSet::new();
    for member in &members {
        let member_toml = parse_toml(&ws_abs.join(member).join("Cargo.toml"))?;
        if let Some(deps) = member_toml.get("dependencies").and_then(|d| d.as_table()) {
            direct.extend(deps.keys().cloned());
        }
    }

    let vendor_dir = ws_abs.join("vendor");
    let mut out = Vec::new();
    let entries = std::fs::read_dir(&vendor_dir).map_err(|e| {
        pyo3::exceptions::PyOSError::new_err(format!("reading {}: {e}", vendor_dir.display()))
    })?;
    for entry in entries.flatten() {
        if entry.file_type().map(|t| t.is_dir()).unwrap_or(false) {
            let name = entry.file_name().to_string_lossy().into_owned();
            if !direct.contains(&name) {
                out.push(format!("{workspace}/vendor/{name}"));
            }
        }
    }
    Ok(out)
}

#[pyfunction]
#[pyo3(name = "GetRustWorkspaceTransitiveDeps")]
fn get_rust_workspace_transitive_deps_py(workspace: &str) -> PyResult<Vec<String>> {
    let root = repository_root()
        .lock()
        .unwrap()
        .clone()
        .unwrap_or_default();
    get_rust_workspace_transitive_deps(&root, workspace)
}

/// Adds Crux prune paths, special cases, prune dirs and additional paths to
/// the licensing tables. Mutates `prune_paths`/`special_cases` in place and
/// returns the new (prune_dirs, additional_paths) tuples.
#[pyfunction]
#[pyo3(name = "AddCruxCredits")]
fn add_crux_credits(
    root: &str,
    prune_paths: &Bound<'_, PySet>,
    special_cases: &Bound<'_, PyDict>,
    prune_dirs: &Bound<'_, PyTuple>,
    additional_paths: &Bound<'_, PyTuple>,
) -> PyResult<(Py<PyTuple>, Py<PyTuple>)> {
    *repository_root().lock().unwrap() = Some(root.to_string());
    let py = root_py(prune_paths);

    for path in data::PRUNE_PATHS {
        prune_paths.add(*path)?;
    }
    for path in get_rust_workspace_transitive_deps(root, "crux/third_party/wasm")? {
        prune_paths.add(path)?;
    }

    for (path, name, url, license, license_files, shipped) in data::SPECIAL_CASES {
        let entry = PyDict::new(py);
        entry.set_item("Name", name)?;
        entry.set_item("URL", url)?;
        if let Some(license) = license {
            entry.set_item("License", license)?;
        }
        if !license_files.is_empty() {
            entry.set_item("License File", PyList::new(py, license_files.iter())?)?;
        }
        if let Some(shipped) = shipped {
            entry.set_item("Shipped", shipped)?;
        }
        special_cases.set_item(path, entry)?;
    }

    // Don't recurse into these directories looking for third-party code.
    let mut prune_list: Vec<String> = prune_dirs.extract()?;
    prune_list.extend(["chromium_src", "node_modules", ".vscode"].map(String::from));

    // Look for a README.chromium directly inside these directories.
    let mut additional_list: Vec<String> = additional_paths.extract()?;
    additional_list.extend([
        join(&["crux", "resources", "crux_new_tab_page_refresh", "state", "background_images"]),
        join(&["crux", "browser", "crux_vpn", "win", "crux_vpn_wireguard_service"]),
        join(&["crux", "components", "filecoin"]),
        join(&["crux", "android", "java", "org", "chromium", "chrome", "browser", "util"]),
    ]);

    // Add all Android libraries since they're not directly contained within
    // a third_party directory (bug-compatible: every dir name at any depth).
    let android_libs = join(&["crux", "third_party", "android_deps", "libs"]);
    let mut stack = vec![Path::new(root).join(&android_libs)];
    while let Some(dir) = stack.pop() {
        if let Ok(entries) = std::fs::read_dir(&dir) {
            for entry in entries.flatten() {
                if entry.file_type().map(|t| t.is_dir()).unwrap_or(false) {
                    let name = entry.file_name().to_string_lossy().into_owned();
                    additional_list.push(format!("{android_libs}/{name}"));
                    stack.push(entry.path());
                }
            }
        }
    }

    Ok((
        PyTuple::new(py, prune_list.iter())?.unbind(),
        PyTuple::new(py, additional_list.iter())?.unbind(),
    ))
}

fn root_py<'py, T>(bound: &Bound<'py, T>) -> Python<'py> {
    bound.py()
}

fn contains_files(path: &Path) -> bool {
    let mut stack = vec![path.to_path_buf()];
    while let Some(dir) = stack.pop() {
        if let Ok(entries) = std::fs::read_dir(&dir) {
            for entry in entries.flatten() {
                match entry.file_type() {
                    Ok(t) if t.is_dir() => stack.push(entry.path()),
                    Ok(_) => return true,
                    Err(_) => {}
                }
            }
        }
    }
    false
}

#[pyfunction]
#[pyo3(name = "ContainsFiles")]
fn contains_files_py(path: &str) -> PyResult<bool> {
    let p = Path::new(path);
    if !p.exists() {
        return Err(pyo3::exceptions::PyAssertionError::new_err(format!(
            "{path} not found"
        )));
    }
    Ok(contains_files(p))
}

#[pyfunction]
#[pyo3(name = "CheckCruxMissingLicense")]
fn check_crux_missing_license(
    py: Python<'_>,
    path: &str,
    error: &Bound<'_, PyAny>,
) -> PyResult<()> {
    if !path.starts_with("crux") {
        return Ok(());
    }
    // crux/third_party/rust and crux/third_party/wasm themselves don't need
    // a license, but all subfolders should.
    if path == join(&["crux", "third_party", "rust"])
        || path == join(&["crux", "third_party", "wasm"])
    {
        return Ok(());
    }
    let rel = path.strip_prefix("crux/").unwrap_or(path);
    let crux_dir = script_path(py)
        .and_then(|p| p.parent().map(|p| p.to_path_buf()))
        .unwrap_or_default();
    let output = Command::new("git")
        .args(["status", "-z", &format!("{rel}/LICENSE")])
        .current_dir(&crux_dir)
        .output()
        .map_err(|e| pyo3::exceptions::PyOSError::new_err(format!("git status: {e}")))?;
    if String::from_utf8_lossy(&output.stdout).starts_with("??") {
        return Ok(()); // Ignore untracked files
    }
    let root = repository_root().lock().unwrap().clone().unwrap_or_default();
    if !contains_files(&Path::new(&root).join(path)) {
        return Ok(()); // Empty directories do not require license.
    }
    println!(
        "\nERROR: missing license information in {path}\n\
         If this is code you added, then you'll have to add the required \
         metadata.\nIf the path that's mentioned isn't something you added, \
         then you probably just need to remove that obsolete path from your \
         local checkout.\n"
    );
    Err(PyErr::from_value(error.clone()))
}

#[pyfunction]
#[pyo3(name = "IsCruxRustCrate", signature = (path=None))]
fn is_crux_rust_crate(path: Option<&str>) -> PyResult<bool> {
    let Some(path) = path.filter(|p| !p.is_empty()) else {
        return Ok(false);
    };
    let rest = path.strip_prefix("crux/").unwrap_or(path);
    let Some(name) = rest.strip_prefix("third_party/rust/") else {
        return Ok(false);
    };
    Ok(!name.is_empty() && !name.contains('/'))
}

#[pyfunction]
#[pyo3(name = "ReportCruxIncompleteMetadataFile")]
fn report_crux_incomplete_metadata_file(path: &str) -> PyResult<()> {
    if !path.starts_with("crux") {
        return Ok(());
    }
    // If there's no LICENSE file in the downloaded code, we place a LICENSE
    // file next to README.chromium; that code then needs no 'License File'.
    let root = repository_root().lock().unwrap().clone().unwrap_or_default();
    if Path::new(&root).join(path).join("LICENSE").is_file() {
        return Ok(());
    }
    Err(PyValueError::new_err(format!(
        "\n\nMETADATA ERROR: missing required fields in README.chromium in \
         {path}\nIf this is code you added, then these metadata fields in \
         generated README.chromium are required: Name, URL, Shipped, License \
         File. You can fix it in one of these ways:\n\
         * If this is a Rust crate that you added and it has a custom License \
         File name, you can configure the custom name in \
         //crux/third_party/rust/chromium_crates_io/gnrt_config.toml.\n\
         * If this is a Rust crate that does not have a LICENSE file, then \
         either add LICENSE file in the same folder where the README.chromium \
         file is if the code has MIT license, or configure the custom \
         relative path to shared Apache-2.0 or MPL-2.0 licenses (in \
         //crux/commone/licenses) in \
         //crux/third_party/rust/chromium_crates_io/gnrt_config.toml\n\
         * If this is a Rust crate that is just a reference to an upstream \
         crate, then add it as an exception to PRUNE_PATHS in \
         //crux/tools/crux_py/crux_license_helper/src/data.rs.\n"
    )))
}

#[pymodule]
fn crux_license_helper(m: &Bound<'_, PyModule>) -> PyResult<()> {
    m.add("CRUX_THIRD_PARTY_DIRS", vec!["vendor"])?;
    m.add("ANDROID_ONLY_PATHS", Vec::<String>::new())?;
    m.add("DESKTOP_ONLY_PATHS", Vec::<String>::new())?;
    m.add_function(wrap_pyfunction!(get_rust_workspace_transitive_deps_py, m)?)?;
    m.add_function(wrap_pyfunction!(add_crux_credits, m)?)?;
    m.add_function(wrap_pyfunction!(check_crux_missing_license, m)?)?;
    m.add_function(wrap_pyfunction!(contains_files_py, m)?)?;
    m.add_function(wrap_pyfunction!(is_crux_rust_crate, m)?)?;
    m.add_function(wrap_pyfunction!(report_crux_incomplete_metadata_file, m)?)?;
    Ok(())
}
