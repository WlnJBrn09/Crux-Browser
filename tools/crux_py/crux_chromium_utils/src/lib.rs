// Rust port of script/crux_chromium_utils.py, importable from Python under
// the same module name and with the same function API. Used by PRESUBMIT
// and by the chromium_src Python overrides that run during the build.

use std::collections::HashMap;
use std::path::{Path, PathBuf};
use std::sync::{Mutex, OnceLock};

use pyo3::exceptions::{PyAssertionError, PyRuntimeError};
use pyo3::prelude::*;
use pyo3::types::{PyAny, PyDict, PyList};

// Committed source markers that exist in fresh checkouts even before
// tools/crux_py/build.sh has produced script/*.abi3.so binaries.
const SRC_DIR_MARKERS: [&str; 2] = [
    "crux/package.json",
    "crux/tools/crux_py/Cargo.toml",
];

fn is_src_dir(dir: &Path) -> bool {
    SRC_DIR_MARKERS.iter().all(|marker| dir.join(marker).is_file())
}

fn assert_err(msg: String) -> PyErr {
    PyAssertionError::new_err(msg)
}

/// Additional extensions which can be appended to the name of the file.
#[pyfunction]
fn get_additional_extensions() -> Vec<&'static str> {
    vec![".lit_mangler.ts"]
}

fn module_dir(py: Python<'_>) -> Option<PathBuf> {
    let module = py.import("crux_chromium_utils").ok()?;
    let file: String = module.getattr("__file__").ok()?.extract().ok()?;
    Path::new(&file).parent().map(|p| p.to_path_buf())
}

fn src_dir_impl(py: Python<'_>) -> PyResult<String> {
    static CACHE: OnceLock<String> = OnceLock::new();
    if let Some(cached) = CACHE.get() {
        return Ok(cached.clone());
    }
    let mut current = match module_dir(py) {
        Some(dir) => dir,
        None => std::env::current_dir().unwrap_or_else(|_| PathBuf::from("/")),
    };
    loop {
        if is_src_dir(&current) {
            let found = current.to_string_lossy().into_owned();
            let _ = CACHE.set(found.clone());
            return Ok(found);
        }
        match current.parent() {
            Some(parent) if parent != current => current = parent.to_path_buf(),
            _ => return Err(PyRuntimeError::new_err("Can't find src/ directory")),
        }
    }
}

/// Searches for src/ dir which includes crux/ dir.
#[pyfunction]
fn get_src_dir(py: Python<'_>) -> PyResult<String> {
    src_dir_impl(py)
}

/// os.path.normpath for OS paths (preserving unresolved leading `..` on
/// relative paths and collapsing `..` at root on absolute paths).
fn normpath(path: &str) -> String {
    use std::path::Component;

    let p = Path::new(path);
    let mut stack: Vec<Component<'_>> = Vec::new();
    let mut is_absolute = false;
    for comp in p.components() {
        match comp {
            Component::Prefix(_) => {
                stack.push(comp);
            }
            Component::RootDir => {
                is_absolute = true;
                stack.push(comp);
            }
            Component::CurDir => {}
            Component::ParentDir => match stack.last() {
                Some(Component::Normal(_)) => {
                    stack.pop();
                }
                Some(Component::RootDir) => {
                    // On absolute paths, `/..` stays at `/`.
                }
                _ => {
                    if !is_absolute {
                        stack.push(Component::ParentDir);
                    }
                }
            },
            Component::Normal(_) => {
                stack.push(comp);
            }
        }
    }
    let mut out = PathBuf::new();
    for comp in stack {
        out.push(comp.as_os_str());
    }
    let s = out.to_string_lossy().into_owned();
    if s.is_empty() {
        ".".to_string()
    } else {
        s
    }
}

fn wspath_impl(py: Python<'_>, path: &str) -> PyResult<String> {
    let joined = if let Some(rest) = path.strip_prefix("//") {
        format!("{}/{rest}", src_dir_impl(py)?)
    } else {
        path.to_string()
    };
    Ok(normpath(&joined))
}

/// Convert workspace path (//chrome/file.txt) to OS path.
#[pyfunction]
fn wspath(py: Python<'_>, path: &str) -> PyResult<String> {
    wspath_impl(py, path)
}

fn abspath(path: &str) -> String {
    let p = Path::new(path);
    if p.is_absolute() {
        normpath(path)
    } else {
        let cwd = std::env::current_dir().unwrap_or_default();
        normpath(&format!("{}/{}", cwd.display(), path))
    }
}

fn relpath(path: &str, start: &str) -> PyResult<String> {
    // Both are absolute in every caller; compute a lexical relative path.
    let path_parts: Vec<&str> = path.split('/').filter(|s| !s.is_empty()).collect();
    let start_parts: Vec<&str> = start.split('/').filter(|s| !s.is_empty()).collect();
    let mut common = 0;
    while common < path_parts.len()
        && common < start_parts.len()
        && path_parts[common] == start_parts[common]
    {
        common += 1;
    }
    let mut rel: Vec<&str> = vec![".."; start_parts.len() - common];
    rel.extend_from_slice(&path_parts[common..]);
    if rel.is_empty() {
        Ok(".".to_string())
    } else {
        Ok(rel.join("/"))
    }
}

/// Convert path into `//crux/chromium_src` override path.
#[pyfunction]
fn get_chromium_src_override(py: Python<'_>, path: &str) -> PyResult<String> {
    if path.is_empty() {
        return Err(assert_err(path.to_string()));
    }
    let abs = abspath(path);
    if !Path::new(&abs).exists() {
        return Err(assert_err(abs));
    }
    let src_dir = src_dir_impl(py)?;
    let src_path = relpath(&abs, &src_dir)?;
    if src_path.starts_with("..") {
        return Err(assert_err(format!("({abs}, {src_dir})")));
    }
    let mut override_path = wspath_impl(py, &format!("//crux/chromium_src/{src_path}"))?;
    if !Path::new(&override_path).exists() {
        for ext in get_additional_extensions() {
            let alt = format!("{override_path}{ext}");
            if Path::new(&alt).exists() {
                override_path = alt;
                break;
            }
        }
    }
    Ok(override_path)
}

/// Convert path into workspace path (//chrome/file.txt).
#[pyfunction]
fn to_wspath(py: Python<'_>, path: &str) -> PyResult<String> {
    if path.is_empty() {
        return Err(assert_err(path.to_string()));
    }
    let abs = abspath(path);
    if !Path::new(&abs).exists() {
        return Err(assert_err(abs));
    }
    let src_dir = src_dir_impl(py)?;
    Ok(format!("//{}", relpath(&abs, &src_dir)?.replace('\\', "/")))
}

/// Inline file from `path` by executing it using `_globals`/`_locals`.
#[pyfunction]
fn inline_file(
    py: Python<'_>,
    path: &str,
    _globals: &Bound<'_, PyDict>,
    _locals: &Bound<'_, PyDict>,
) -> PyResult<()> {
    let path = wspath_impl(py, path)?;
    let source = std::fs::read_to_string(&path).map_err(|e| {
        pyo3::exceptions::PyOSError::new_err(format!("reading {path}: {e}"))
    })?;
    let builtins = py.import("builtins")?;
    // Compile first to set the location explicitly so stacktraces show the
    // actual filename instead of '<string>'.
    let code = builtins.call_method1("compile", (source, path.as_str(), "exec"))?;
    builtins.call_method1("exec", (code, _globals, _locals))?;
    Ok(())
}

/// Inline `__file__` override from `//crux/chromium_src`.
#[pyfunction]
fn inline_chromium_src_override(
    py: Python<'_>,
    _globals: &Bound<'_, PyDict>,
    _locals: &Bound<'_, PyDict>,
) -> PyResult<()> {
    let orig_file: Option<String> = match _globals.get_item("__file__")? {
        Some(v) => v.extract().ok(),
        None => None,
    };
    let Some(orig_file) = orig_file.filter(|s| !s.is_empty()) else {
        return Err(PyRuntimeError::new_err(
            "__file__ is not set to inline from //crux/chromium_src. \
             Use inline_file() with full path instead.",
        ));
    };
    let override_path = get_chromium_src_override(py, &orig_file)?;
    inline_file(py, &override_path, _globals, _locals)
}

/// `foo.ts` => `foo-chromium.ts`, `bar.css.js` => `bar-chromium.css.js`.
#[pyfunction]
fn get_webui_overriden_file_name(file_name: &str) -> String {
    let bits: Vec<&str> = file_name.split('.').collect();
    format!("{}-chromium.{}", bits[0], bits[1..].join("."))
}

/// Files overridden by chromium_src but still referenced.
#[pyfunction]
fn get_webui_overridden_but_referenced_files(folder: &str, in_files: Vec<String>) -> Vec<String> {
    let mut out = Vec::new();
    for file in in_files {
        let overridden = get_webui_overriden_file_name(&file);
        if Path::new(folder).join(&overridden).exists() {
            out.push(overridden);
        }
    }
    out
}

/// Context manager that temporarily adds `path` to sys.path.
#[pyclass]
struct SysPath {
    path: String,
    position: Option<usize>,
    existed: bool,
}

#[pymethods]
impl SysPath {
    fn __enter__(&mut self, py: Python<'_>) -> PyResult<()> {
        let sys = py.import("sys")?;
        let sys_path: Bound<'_, PyList> = sys.getattr("path")?.cast_into()?;
        self.existed = sys_path.iter().any(|p| {
            p.extract::<String>().map(|s| s == self.path).unwrap_or(false)
        });
        if !self.existed {
            match self.position {
                None => sys_path.append(self.path.as_str())?,
                Some(pos) => sys_path.insert(pos, self.path.as_str())?,
            }
        }
        Ok(())
    }

    #[pyo3(signature = (_exc_type=None, _exc_val=None, _exc_tb=None))]
    fn __exit__(
        &self,
        py: Python<'_>,
        _exc_type: Option<Bound<'_, PyAny>>,
        _exc_val: Option<Bound<'_, PyAny>>,
        _exc_tb: Option<Bound<'_, PyAny>>,
    ) -> PyResult<bool> {
        if !self.existed {
            let sys = py.import("sys")?;
            let sys_path: Bound<'_, PyList> = sys.getattr("path")?.cast_into()?;
            let last_matches = sys_path
                .iter()
                .last()
                .and_then(|p| p.extract::<String>().ok())
                .map(|s| s == self.path)
                .unwrap_or(false);
            if last_matches {
                sys_path.call_method0("pop")?;
            } else {
                sys_path.call_method1("remove", (self.path.as_str(),))?;
            }
        }
        Ok(false)
    }
}

#[pyfunction]
#[pyo3(signature = (path, position=None))]
fn sys_path(py: Python<'_>, path: &str, position: Option<usize>) -> PyResult<SysPath> {
    Ok(SysPath {
        path: wspath_impl(py, path)?,
        position,
        existed: false,
    })
}

fn json_cache() -> &'static Mutex<HashMap<String, Py<PyAny>>> {
    static CACHE: OnceLock<Mutex<HashMap<String, Py<PyAny>>>> = OnceLock::new();
    CACHE.get_or_init(|| Mutex::new(HashMap::new()))
}

/// Return parsed `file_path` (cached, like the Python lru_cache version).
#[pyfunction]
fn parse_json_file_cached(py: Python<'_>, file_path: &str) -> PyResult<Py<PyAny>> {
    if let Some(hit) = json_cache().lock().unwrap().get(file_path) {
        return Ok(hit.clone_ref(py));
    }
    let text = std::fs::read_to_string(file_path).map_err(|e| {
        pyo3::exceptions::PyOSError::new_err(format!("reading {file_path}: {e}"))
    })?;
    let json = py.import("json")?;
    let parsed: Py<PyAny> = json.call_method1("loads", (text,))?.unbind();
    json_cache()
        .lock()
        .unwrap()
        .insert(file_path.to_string(), parsed.clone_ref(py));
    Ok(parsed)
}

/// Return value of `key` from the JSON file at `file_path`.
#[pyfunction]
fn get_json_value(py: Python<'_>, file_path: &str, key: &str) -> PyResult<Py<PyAny>> {
    let parsed = parse_json_file_cached(py, file_path)?;
    let bound = parsed.bind(py);
    let value = bound.call_method1("get", (key,))?;
    if value.is_none() {
        return Err(PyRuntimeError::new_err(format!(
            "Python-checked value should be explicitly set during gn gen: \
             {key} value not found in {file_path}"
        )));
    }
    Ok(value.unbind())
}

#[pymodule]
fn crux_chromium_utils(m: &Bound<'_, PyModule>) -> PyResult<()> {
    m.add_function(wrap_pyfunction!(get_additional_extensions, m)?)?;
    m.add_function(wrap_pyfunction!(get_src_dir, m)?)?;
    m.add_function(wrap_pyfunction!(wspath, m)?)?;
    m.add_function(wrap_pyfunction!(get_chromium_src_override, m)?)?;
    m.add_function(wrap_pyfunction!(to_wspath, m)?)?;
    m.add_function(wrap_pyfunction!(inline_file, m)?)?;
    m.add_function(wrap_pyfunction!(inline_chromium_src_override, m)?)?;
    m.add_function(wrap_pyfunction!(get_webui_overriden_file_name, m)?)?;
    m.add_function(wrap_pyfunction!(get_webui_overridden_but_referenced_files, m)?)?;
    m.add_function(wrap_pyfunction!(sys_path, m)?)?;
    m.add_function(wrap_pyfunction!(parse_json_file_cached, m)?)?;
    m.add_function(wrap_pyfunction!(get_json_value, m)?)?;
    Ok(())
}
