use std::fs::File;
use std::io::{self, Read};
use std::path::Path;
use std::process::Command;
use std::sync::{Mutex, Once};
use std::time::Duration;
use sha2::{Digest, Sha256};

const API: &str = "https://api.github.com/repos/Im7ames/flame-browser/releases/latest";
const DOWNLOADS: &str = "https://github.com/Im7ames/flame-browser/releases/download";
const ASSET: &str = if cfg!(windows) { "Flame.exe" } else if cfg!(target_os = "macos") { "Flame-macos.dmg" } else { "Flame-ubuntu.deb" };
static START: Once = Once::new();
static READY: Mutex<Option<Update>> = Mutex::new(None);
struct Update { tag: String, dir: tempfile::TempDir, error: Option<String> }

fn version(tag: &str) -> Option<[u32; 3]> {
    let parts: Vec<_> = tag.strip_prefix('v')?.split('.').map(|n| {
        if n.is_empty() || !n.bytes().all(|c| c.is_ascii_digit()) { return None; }
        n.parse().ok()
    }).collect::<Option<_>>()?;
    parts.try_into().ok()
}

fn curl() -> Command {
    #[cfg(windows)]
    let mut cmd = {
        use std::os::windows::process::CommandExt;
        let mut command = Command::new(Path::new(&std::env::var_os("SystemRoot").unwrap_or_default()).join("System32/curl.exe"));
        command.creation_flags(0x08000000);
        command
    };
    #[cfg(not(windows))]
    let mut cmd = Command::new("/usr/bin/curl");
    cmd.args(["-q", "--fail", "--silent", "--location", "--proto", "=https", "--proto-redir", "=https", "--connect-timeout", "15", "--max-time", "900"]);
    cmd
}

fn check(current: [u32; 3]) -> Option<Update> {
    let result = curl().args(["--max-filesize", "2097152", API]).output().ok()?;
    if !result.status.success() { return None; }
    let release: serde_json::Value = serde_json::from_slice(&result.stdout).ok()?;
    let tag = release["tag_name"].as_str()?;
    if release["draft"] != false || release["prerelease"] != false || version(tag)? <= current { return None; }
    let asset = release["assets"].as_array()?.iter().find(|a| a["name"] == ASSET)?;
    let expected = asset["digest"].as_str()?.strip_prefix("sha256:")?;
    let size = asset["size"].as_u64()?;
    if size == 0 || size > 2_000_000_000 || expected.len() != 64 { return None; }
    let dir = tempfile::Builder::new().prefix("flame-update-").tempdir().ok()?;
    let path = dir.path().join(ASSET);
    let url = format!("{DOWNLOADS}/{tag}/{ASSET}");
    if !curl().arg("--max-filesize").arg(size.to_string()).arg("--output").arg(&path).arg(url).status().ok()?.success() { return None; }
    let mut file = File::open(path).ok()?;
    if file.metadata().ok()?.len() != size { return None; }
    let mut hash = Sha256::new();
    let mut buf = [0u8; 65536];
    loop {
        let n = file.read(&mut buf).ok()?;
        if n == 0 { break; }
        hash.update(&buf[..n]);
    }
    let actual: String = hash.finalize().iter().map(|byte| format!("{byte:02x}")).collect();
    if actual != expected { return None; }
    Some(Update { tag: tag.into(), dir, error: None })
}

pub fn start(ctx: egui::Context) {
    let Some(current) = option_env!("FLAME_VERSION").and_then(version) else { return };
    if current == [0, 0, 0] { return; }
    START.call_once(|| {
        std::thread::spawn(move || loop {
            if let Some(update) = check(current) {
                *READY.lock().unwrap() = Some(update);
                ctx.request_repaint();
                break;
            }
            std::thread::sleep(Duration::from_secs(6 * 3600));
        });
    });
}

fn install(path: &Path) -> io::Result<()> {
    #[cfg(windows)]
    let mut cmd = {
        let mut cmd = Command::new(path);
        cmd.args(["/SILENT", "/NORESTART", "/FLAMEUPDATE=1", "/CLOSEAPPLICATIONS"]);
        cmd
    };
    #[cfg(not(windows))]
    let mut cmd = {
        #[cfg(target_os = "macos")]
        {
            let exe = std::env::current_exe()?;
            let bundle = exe.ancestors().nth(3).filter(|p| p.extension().is_some_and(|x| x == "app"))
                .ok_or_else(|| io::Error::other("Move Flame to Applications and try again"))?;
            tempfile::tempdir_in(bundle.parent().ok_or_else(|| io::Error::other("Missing app folder"))?)?;
        }
        let script = if cfg!(target_os = "macos") {
            r#"set -eu
while kill -0 "$1" 2>/dev/null; do sleep 1; done
target=${3%/Contents/MacOS/*}
case "$target" in *.app) ;; *) exit 1;; esac
installer=$2
folder=$(mktemp -d "$(dirname "$target")/.flame-install.XXXXXXXX")
mount="$folder/mount"
mkdir "$mount"
cleanup() {
    hdiutil detach "$mount" >/dev/null 2>&1 || true
    if test -d "$folder/previous.app"; then
        if ! test -d "$target"; then mv "$folder/previous.app" "$target"; fi
    fi
    if test -d "$target"; then open "$target"; fi
}
trap cleanup EXIT
hdiutil attach -nobrowse -readonly -mountpoint "$mount" "$installer"
set -- "$mount"/*.app
test "$#" -eq 1
test -d "$1/Contents/MacOS"
ditto "$1" "$folder/new.app"
hdiutil detach "$mount"
mv "$target" "$folder/previous.app"
mv "$folder/new.app" "$target"
if ! open "$target"; then
    mv "$target" "$folder/failed.app"
    mv "$folder/previous.app" "$target"
    exit 1
fi
trap - EXIT
rm -rf "$folder"
rm -f "$installer"
rmdir "$(dirname "$installer")""#
        } else {
            r#"while kill -0 "$1" 2>/dev/null; do sleep 1; done
/usr/bin/pkexec /usr/bin/dpkg -i "$2"
rm -f "$2"
rmdir "$(dirname "$2")"
exec /usr/bin/flame"#
        };
        let mut cmd = Command::new("/bin/sh");
        cmd.arg("-c").arg(script).arg("flame-update").arg(std::process::id().to_string()).arg(path).arg(std::env::current_exe()?);
        cmd
    };
    cmd.spawn().map(|_| ())
}

pub fn prompt(ctx: &egui::Context) -> bool {
    let mut ready = READY.lock().unwrap();
    let Some(update) = ready.as_mut() else { return false };
    let mut restart = false;
    let mut later = false;
    egui::Window::new("Flame update").collapsible(false).resizable(false).show(ctx, |ui| {
        ui.label(format!("Flame {} is ready. Restart to install it?", update.tag));
        if let Some(error) = &update.error { ui.label(error); }
        ui.horizontal(|ui| {
            restart = ui.button("Restart and install").clicked();
            later = ui.button("Later").clicked();
        });
    });
    if restart {
        match install(&update.dir.path().join(ASSET)) {
            Ok(()) => { let _ = ready.take().unwrap().dir.keep(); return true; }
            Err(err) => update.error = Some(format!("Could not start the installer: {err}")),
        }
    } else if later { ready.take(); }
    false
}
