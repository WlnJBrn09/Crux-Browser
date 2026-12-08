#!/usr/bin/env python3
"""Register Crux in desktop choosers without changing the user's defaults."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

DESKTOP_ID = 'crux-browser.desktop'
MENU_ID = 'setup.default.browser.crux'
MENU_ENTRY = {
    'icon': '', 'label': 'Crux Browser',
    'when': 'command -v crux-browser >/dev/null',
    'checked': '[[ "$(omarchy-cmd-default-browser)" == "crux-browser.desktop" ]]',
    'action': 'env -u BROWSER XDG_CURRENT_DESKTOP= xdg-settings set default-web-browser crux-browser.desktop',
}


def write_atomic(path, text):
    path.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.NamedTemporaryFile(mode='w', encoding='utf-8', dir=path.parent,
                                     prefix='.crux-', delete=False) as f:
        f.write(text)
        temporary = Path(f.name)
    temporary.chmod(path.stat().st_mode & 0o777 if path.exists() else 0o600)
    temporary.replace(path)


def add_associations(text, types):
    lines = text.splitlines()
    output, section, found, has_section = [], '', set(), False
    def missing():
        output.extend(f'{mime}={DESKTOP_ID};' for mime in types if mime not in found)
    for line in lines:
        if line.startswith('[') and line.endswith(']'):
            if section == 'Added Associations':
                missing()
            section = line[1:-1]
            has_section |= section == 'Added Associations'
        if section in ('Added Associations', 'Removed Associations') and '=' in line:
            key, value = line.split('=', 1)
            if key in types:
                apps = [app for app in value.split(';') if app]
                if section == 'Added Associations':
                    found.add(key)
                    if DESKTOP_ID not in apps:
                        apps.append(DESKTOP_ID)
                else:
                    apps = [app for app in apps if app != DESKTOP_ID]
                line = key + '=' + ';'.join(apps) + (';' if apps else '')
        output.append(line)
    if section == 'Added Associations':
        missing()
    elif not has_section:
        output.extend(['', '[Added Associations]'])
        missing()
    return '\n'.join(output) + '\n'


def uncomment(text):
    pattern = r'("(?:\\.|[^"\\])*")|//[^\n]*|/\*.*?\*/'
    return re.sub(pattern, lambda m: m[1] or ' ' * len(m[0]), text, flags=re.S)


def add_menu_entry(text):
    stripped = uncomment(text)
    parsed = json.loads(re.sub(r'("(?:\\.|[^"\\])*")|,(\s*[}\]])',
                              lambda m: m[1] or m[2], stripped))
    if MENU_ID in parsed:
        return text
    end = stripped.rfind('}')
    prefix = text[:end]
    # Insert any comma before trailing comments, preserving their contents.
    meaningful_end = len(uncomment(prefix).rstrip())
    if parsed and not uncomment(prefix)[:meaningful_end].endswith(','):
        prefix = prefix[:meaningful_end] + ',' + prefix[meaningful_end:]
    return prefix.rstrip() + '\n  ' + json.dumps(MENU_ID) + ': ' + json.dumps(
        MENU_ENTRY, ensure_ascii=False) + '\n' + text[end:]


def register(config, desktop):
    types = next(line.split('=', 1)[1].strip(';').split(';')
                 for line in desktop.read_text().splitlines() if line.startswith('MimeType='))
    path = config / 'mimeapps.list'
    before = path.read_text() if path.exists() else ''
    after = add_associations(before, types)
    if after != before:
        if path.exists() and not path.with_suffix('.list.crux-backup').exists():
            shutil.copy2(path, path.with_suffix('.list.crux-backup'))
        write_atomic(path, after)
    menu = config / 'omarchy/extensions/omarchy-menu.jsonc'
    if not menu.exists():
        return
    before = menu.read_text()
    after = add_menu_entry(before)
    if after != before:
        backup = menu.with_suffix('.jsonc.crux-backup')
        if not backup.exists():
            shutil.copy2(menu, backup)
        write_atomic(menu, after)
        try:
            subprocess.run(['omarchy', 'menu', 'refresh'], timeout=3,
                           stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, check=False)
        except (OSError, subprocess.TimeoutExpired):
            pass


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--config-dir', type=Path, default=Path(
        os.environ.get('XDG_CONFIG_HOME', str(Path.home() / '.config'))))
    parser.add_argument('--desktop-file', type=Path,
                        default=Path('/usr/share/applications/crux-browser.desktop'))
    args = parser.parse_args()
    register(args.config_dir, args.desktop_file)
