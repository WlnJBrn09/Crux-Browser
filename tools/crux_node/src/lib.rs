// Rust ports of the former build/commands/lib leaf modules
// (calculateFileChecksum, ciDetect, commandsUtils, processUtil), exposed
// to Node via N-API. The same-named .js/.ts files are thin loaders.

#[macro_use]
extern crate napi_derive;

use std::io::Read;
use std::process::Command;

use md5::Md5;
use napi::bindgen_prelude::*;
use napi::{Env, Task};
use sha1::Sha1;
use sha2::{Digest, Sha256};

fn to_hex(bytes: &[u8]) -> String {
    bytes.iter().map(|b| format!("{b:02x}")).collect()
}

// ---------------------------------------------------------------------------
// calculateFileChecksum (was calculateFileChecksum.js)
// ---------------------------------------------------------------------------

pub struct ChecksumTask {
    file_path: String,
    algorithm: String,
}

impl Task for ChecksumTask {
    type Output = String;
    type JsValue = String;

    fn compute(&mut self) -> Result<Self::Output> {
        let algo = self.algorithm.to_lowercase().replace('-', "");
        if !matches!(algo.as_str(), "sha256" | "sha1" | "md5") {
            return Err(Error::from_reason(format!(
                "CalculateFileChecksum error using algorithm \"{}\" at path \
                 \"{}\": Digest method not supported",
                self.algorithm, self.file_path
            )));
        }
        let mut file = std::fs::File::open(&self.file_path).map_err(|e| {
            Error::from_reason(format!(
                "CalculateFileChecksum error in FileStream at path \"{}\": {e}",
                self.file_path
            ))
        })?;
        let mut buf = [0u8; 64 * 1024];
        macro_rules! hash_with {
            ($hasher:expr) => {{
                let mut hasher = $hasher;
                loop {
                    let n = file.read(&mut buf).map_err(|e| {
                        Error::from_reason(format!(
                            "CalculateFileChecksum error in FileStream at path \
                             \"{}\": {e}",
                            self.file_path
                        ))
                    })?;
                    if n == 0 {
                        break;
                    }
                    hasher.update(&buf[..n]);
                }
                to_hex(&hasher.finalize())
            }};
        }
        Ok(match algo.as_str() {
            "sha1" => hash_with!(Sha1::new()),
            "md5" => hash_with!(Md5::new()),
            _ => hash_with!(Sha256::new()),
        })
    }

    fn resolve(&mut self, _env: Env, output: Self::Output) -> Result<Self::JsValue> {
        Ok(output)
    }
}

#[napi]
pub fn calculate_file_checksum(
    file_path: String,
    algorithm: Option<String>,
) -> AsyncTask<ChecksumTask> {
    AsyncTask::new(ChecksumTask {
        file_path,
        algorithm: algorithm.unwrap_or_else(|| "sha256".to_string()),
    })
}

// ---------------------------------------------------------------------------
// ciDetect (was ciDetect.ts)
// ---------------------------------------------------------------------------

fn env_value(env: &Option<Object<'_>>, name: &str) -> Option<String> {
    match env {
        Some(obj) => obj.get::<String>(name).ok().flatten(),
        None => std::env::var(name).ok(),
    }
}

#[napi]
pub fn is_teamcity() -> bool {
    std::env::var_os("TEAMCITY_VERSION").is_some()
}

#[napi]
pub fn detect_ci(env: Option<Object<'_>>) -> bool {
    // A recipe sets CRUX_RECIPES_ENGINE; what CI still needs comes from its
    // builder instead.
    if env_value(&env, "CRUX_RECIPES_ENGINE").is_some() {
        return false;
    }
    env_value(&env, "BUILD_ID").is_some() || env_value(&env, "TEAMCITY_VERSION").is_some()
}

// Matches depot_tools' gclient AI-agent env var list.
const AI_AGENT_ENV_VARS: [&str; 7] = [
    "GEMINI_CLI",
    "CLAUDECODE",
    "ANTIGRAVITY_AGENT",
    "CODEX_SANDBOX",
    "CURSOR_AGENT",
    "COPILOT_CLI",
    "AI_AGENT",
];

#[napi]
pub fn active_ai_agent_env_vars(env: Option<Object<'_>>) -> Vec<String> {
    AI_AGENT_ENV_VARS
        .iter()
        .filter(|name| match env_value(&env, name) {
            Some(value) => !["", "0", "false"].contains(&value.to_lowercase().as_str()),
            None => false,
        })
        .map(|s| s.to_string())
        .collect()
}

// ---------------------------------------------------------------------------
// commandsUtils (was commandsUtils.ts)
// ---------------------------------------------------------------------------

/// Collects values into an array (commander argParser helper).
#[napi]
pub fn collect(value: String, accumulator: Option<Vec<String>>) -> Vec<String> {
    let mut accumulator = accumulator.unwrap_or_default();
    accumulator.push(value);
    accumulator
}

/// parseInt(string, 10) with JS semantics (prefix parse, NaN if no digits).
/// Use instead of parseInt directly as a commander parser, where the
/// default value would leak into parseInt's radix parameter.
#[napi]
pub fn parse_integer(string: String) -> f64 {
    let s = string.trim_start();
    let (sign, digits_part) = match s.strip_prefix('-') {
        Some(rest) => (-1.0, rest),
        None => (1.0, s.strip_prefix('+').unwrap_or(s)),
    };
    let digits: String = digits_part.chars().take_while(|c| c.is_ascii_digit()).collect();
    if digits.is_empty() {
        return f64::NAN;
    }
    sign * digits.parse::<f64>().unwrap_or(f64::INFINITY)
}

/// Parses a boolean value from a string; exits(1) on non-booleans, like the
/// JS version (JSON.parse semantics for the literals true/false).
#[napi]
pub fn parse_boolean(value: String) -> bool {
    match value.trim() {
        "true" => true,
        "false" => false,
        _ => {
            eprintln!("Value is not a boolean: {value}");
            std::process::exit(1);
        }
    }
}

/// Returns argv tokens not consumed as declared command arguments:
/// command.args entries whose command.processedArgs slot is undefined.
#[napi]
pub fn get_passthrough_args(command: Object<'_>) -> Result<Vec<String>> {
    let args: Vec<String> = command
        .get_named_property::<Vec<String>>("args")
        .unwrap_or_default();
    let processed: Vec<Unknown<'_>> = command
        .get_named_property::<Vec<Unknown<'_>>>("processedArgs")
        .unwrap_or_default();
    Ok(args
        .into_iter()
        .enumerate()
        .filter(|(index, _)| {
            processed
                .get(*index)
                .map(|v| matches!(v.get_type(), Ok(napi::ValueType::Undefined)))
                .unwrap_or(true)
        })
        .map(|(_, arg)| arg)
        .collect())
}

// ---------------------------------------------------------------------------
// processUtil (was processUtil.ts)
// ---------------------------------------------------------------------------

fn direct_child_pids_posix(ppid: u32) -> Vec<u32> {
    let Ok(out) = Command::new("pgrep").args(["-P", &ppid.to_string()]).output() else {
        return Vec::new();
    };
    if !out.status.success() {
        return Vec::new();
    }
    String::from_utf8_lossy(&out.stdout)
        .split_whitespace()
        .filter_map(|s| s.parse::<u32>().ok())
        .collect()
}

fn kill_posix_subtree(pid: u32) {
    for child in direct_child_pids_posix(pid) {
        kill_posix_subtree(child);
    }
    // Process may already have exited; ignore errors.
    unsafe {
        libc::kill(pid as libc::pid_t, libc::SIGKILL);
    }
}

/// Stop a process and its descendants. POSIX walks descendants via pgrep
/// before SIGKILL; Windows uses taskkill /T /F.
#[napi]
pub fn kill_process_tree(child: Option<Object<'_>>) {
    let Some(child) = child else { return };
    let pid: Option<u32> = child.get::<u32>("pid").ok().flatten();
    let Some(pid) = pid.filter(|p| *p != 0) else {
        return;
    };
    if cfg!(windows) {
        let _ = Command::new("taskkill")
            .args(["/PID", &pid.to_string(), "/T", "/F"])
            .output();
    } else {
        kill_posix_subtree(pid);
    }
}
