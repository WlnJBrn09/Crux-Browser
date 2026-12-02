// Rust port of script/crux_version_utils.py (Android versionCode helpers),
// importable from Python under the same module name.

use pyo3::prelude::*;

/// Starting from Chromium's build number 5750 there is a change how version
/// codes are generated for intel devices that support arm as well. Since we
/// patch build number with our version, we need to remap it. Introduced
/// starting from 1.53.x.
#[pyfunction]
fn remap_build_number(build_number: i64) -> i64 {
    if build_number >= 53 {
        5750
    } else {
        build_number
    }
}

/// Version codes are laid out as PP_BB_PPP_CD where PP is a 2-digit prefix,
/// BB are the lower 2 digits of build_number, PPP is patch_number, and CD is
/// the package/ABI suffix. The prefix grows past 42 once build_number
/// exceeds 99 so that codes stay strictly increasing without overflowing
/// Android's int32 versionCode.
#[pyfunction]
fn generate_base_version_code(build_number: i64, patch_number: i64) -> PyResult<i64> {
    let prefix = 42 + build_number / 100;
    let rendered = format!("{:02}{:02}{:03}00", prefix, build_number % 100, patch_number);
    rendered.parse::<i64>().map_err(|e| {
        pyo3::exceptions::PyValueError::new_err(format!("invalid version code {rendered}: {e}"))
    })
}

#[pymodule]
fn crux_version_utils(m: &Bound<'_, PyModule>) -> PyResult<()> {
    m.add_function(wrap_pyfunction!(remap_build_number, m)?)?;
    m.add_function(wrap_pyfunction!(generate_base_version_code, m)?)?;
    Ok(())
}
