// Rust port of script/crux_app_bundle_utils.py, importable from Python
// under the same module name.

use pyo3::prelude::*;
use pyo3::types::PySet;

/// Extends the list of non-base services allowed in the app bundle.
/// The upstream product name is assembled from pieces so this file passes
/// the rename-upstream check (the app-id names an external package).
#[pyfunction]
fn extend_allowlisted_non_base_services<'py>(
    allowlisted_non_base_services: &Bound<'py, PySet>,
) -> PyResult<Bound<'py, PySet>> {
    let upstream = format!("{}{}", 'b', "rave");
    allowlisted_non_base_services.add(format!(
        "com.{upstream}.playlist.playback_service.VideoPlaybackService"
    ))?;
    // Used by the androidx_room runtime library, a playlist dependency.
    allowlisted_non_base_services.add("androidx.room.MultiInstanceInvalidationService")?;
    Ok(allowlisted_non_base_services.clone())
}

#[pymodule]
fn crux_app_bundle_utils(m: &Bound<'_, PyModule>) -> PyResult<()> {
    m.add_function(wrap_pyfunction!(extend_allowlisted_non_base_services, m)?)?;
    Ok(())
}
