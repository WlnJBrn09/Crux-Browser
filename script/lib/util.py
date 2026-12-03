# Copyright (c) 2021 The Brave Authors. All rights reserved.
# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this file,
# You can obtain one at http://mozilla.org/MPL/2.0/.

from __future__ import print_function

import atexit
import contextlib
import errno
import os
import re
import shutil
import subprocess
import sys
import tarfile
import tempfile
import zipfile

from .config import is_verbose_mode

_CREDENTIAL_URL_RE = re.compile(r'(https?://)([^/\s@]+)@')
_SENSITIVE_FLAGS = frozenset({'--private_key_passphrase', '--password', '--token'})


def _redact_argv(argv):
    """Return a log-safe string representation of argv with secrets redacted."""
    if isinstance(argv, str):
        return _CREDENTIAL_URL_RE.sub(r'\1***@', argv)
    redacted = []
    redact_next = False
    for arg in argv:
        text = str(arg)
        if redact_next:
            redacted.append('***')
            redact_next = False
            continue
        if text in _SENSITIVE_FLAGS:
            redacted.append(text)
            redact_next = True
            continue
        if any(text.startswith(flag + '=') for flag in _SENSITIVE_FLAGS):
            flag = text.split('=', 1)[0]
            redacted.append(flag + '=***')
            continue
        redacted.append(_CREDENTIAL_URL_RE.sub(r'\1***@', text))
    return ' '.join(redacted)


def validate_tar_member(member, destination):
    """Raise ValueError if a tar member would write or link outside destination."""
    dest_real = os.path.realpath(destination)
    if os.path.isabs(member.name):
        raise ValueError(f'Unsafe absolute tar member path: {member.name!r}')
    if member.isdev() or member.isfifo():
        raise ValueError(f'Unsafe special tar member: {member.name!r}')
    target = os.path.realpath(os.path.join(dest_real, member.name))
    if os.path.commonpath([dest_real, target]) != dest_real:
        raise ValueError(f'Tar member escapes destination: {member.name!r}')
    if member.issym() or member.islnk():
        if os.path.isabs(member.linkname):
            raise ValueError(
                f'Unsafe absolute tar link target: {member.linkname!r}'
            )
        base = os.path.dirname(target) if member.issym() else dest_real
        link_target = os.path.realpath(os.path.join(base, member.linkname))
        if os.path.commonpath([dest_real, link_target]) != dest_real:
            raise ValueError(
                f'Tar link escapes destination: {member.name!r} -> {member.linkname!r}'
            )


def tempdir(prefix=''):
    directory = tempfile.mkdtemp(prefix=prefix)
    atexit.register(shutil.rmtree, directory)
    return directory


@contextlib.contextmanager
def scoped_cwd(path):
    cwd = os.getcwd()
    os.chdir(path)
    try:
        yield
    finally:
        os.chdir(cwd)


@contextlib.contextmanager
def scoped_env(key, value):
    origin = ''
    if key in os.environ:
        origin = os.environ[key]
    os.environ[key] = value
    try:
        yield
    finally:
        os.environ[key] = origin


def extract_tarball(tarball_path, member, destination):
    with tarfile.open(tarball_path) as tarball:
        tarinfo = (
            member
            if isinstance(member, tarfile.TarInfo)
            else tarball.getmember(member)
        )
        validate_tar_member(tarinfo, destination)
        if not hasattr(tarfile, 'data_filter'):
            raise RuntimeError(
                'Python tarfile lacks the data filter; refusing to extract'
            )
        tarball.extract(tarinfo, destination, filter='data')


def get_lzma_exec():
    root_src_dir = os.path.abspath(
        os.path.join(os.path.dirname(__file__), *[os.pardir] * 3)
    )
    if sys.platform == 'win32':
        lzma_exec = os.path.join(
            root_src_dir, "third_party", "lzma_sdk", "bin", "win64", "7za.exe"
        )
    elif sys.platform == 'darwin':
        lzma_exec = os.path.join(
            root_src_dir,
            "..",
            "..",
            "third_party",
            "lzma_sdk",
            "bin",
            "mac64",
            "7zz",
        )
    else:
        lzma_exec = '7zr'  # Use system 7zr.
    return lzma_exec


def validate_zip_member(member, destination):
    """Raise ValueError if a zip member would write or link outside destination."""
    dest_real = os.path.realpath(destination)
    name = member.filename
    if os.path.isabs(name) or name.startswith(('/', '\\')):
        raise ValueError(f'Unsafe absolute zip member path: {name!r}')
    target = os.path.realpath(os.path.join(dest_real, name))
    if os.path.commonpath([dest_real, target]) != dest_real:
        raise ValueError(f'Zip member escapes destination: {name!r}')
    return target


def _is_zip_symlink(member):
    # Unix symlink entries store S_IFLNK in the high external_attr bits.
    return (member.external_attr >> 16) & 0o170000 == 0o120000


def extract_zip(zip_path, destination, path_prefix=None):
    # Extract in Python (never via the `unzip` CLI) so every member is
    # confined to `destination`: absolute paths, `..` escapes and links
    # pointing outside are rejected before anything is written.
    dest_real = os.path.realpath(destination)
    os.makedirs(dest_real, exist_ok=True)
    with zipfile.ZipFile(zip_path) as z:
        members = z.infolist()
        if path_prefix is not None:
            members = [
                m for m in members if m.filename.startswith(path_prefix)
            ]
        # Validate the whole archive before writing any member.
        targets = {m.filename: validate_zip_member(m, dest_real)
                   for m in members}
        for member in members:
            target = targets[member.filename]
            if member.is_dir():
                os.makedirs(target, exist_ok=True)
                continue
            os.makedirs(os.path.dirname(target), exist_ok=True)
            if _is_zip_symlink(member):
                link_target = z.read(member).decode('utf-8')
                if os.path.isabs(link_target):
                    raise ValueError(
                        f'Unsafe absolute zip link target: {link_target!r}'
                    )
                resolved = os.path.realpath(
                    os.path.join(os.path.dirname(target), link_target)
                )
                if os.path.commonpath([dest_real, resolved]) != dest_real:
                    raise ValueError(
                        f'Zip link escapes destination: '
                        f'{member.filename!r} -> {link_target!r}'
                    )
                if os.path.lexists(target):
                    os.remove(target)
                os.symlink(link_target, target)
                continue
            with z.open(member) as src, open(target, 'wb') as dst:
                shutil.copyfileobj(src, dst)
            mode = (member.external_attr >> 16) & 0o777
            if mode:
                os.chmod(target, mode)


def make_zip(zip_file_path, files, dirs):
    safe_unlink(zip_file_path)
    # This code originally comes from Electron. It is not entirely clear why the
    # implementation has a special case for macOS. It seems likely that it is to
    # support symlinks. The special macOS implementation has one subtle
    # difference to the pure-Python one further below: It does not error out for
    # missing files.
    if sys.platform == 'darwin':
        files += dirs
        execute(['zip', '-r', '-y', zip_file_path] + files)
    else:
        with zipfile.ZipFile(
            zip_file_path, "w", zipfile.ZIP_DEFLATED, allowZip64=True
        ) as zip_file:
            for filename in files:
                zip_file.write(filename, filename)
            for dirname in dirs:
                for root, _, filenames in os.walk(dirname):
                    for f in filenames:
                        zip_file.write(os.path.join(root, f))


def make_7z(archive_file_path, files, dirs):
    safe_unlink(archive_file_path)
    files += dirs
    execute([get_lzma_exec(), 'a', '-t7z', '-mx7', archive_file_path] + files)


def rm_rf(path):
    try:
        shutil.rmtree(path)
    except OSError:
        pass


def safe_unlink(path):
    try:
        os.unlink(path)
    except OSError as e:
        if e.errno != errno.ENOENT:
            raise


def safe_mkdir(path):
    try:
        os.makedirs(path)
    except OSError as e:
        if e.errno != errno.EEXIST:
            raise


def execute(argv, env=os.environ):  # pylint: disable=dangerous-default-value
    argv_string = _redact_argv(argv)
    if is_verbose_mode():
        print(argv_string)
    try:
        with subprocess.Popen(
            argv,
            env=env,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
            encoding='utf-8',
            universal_newlines=True,
        ) as process:
            stdout, stderr = process.communicate()
        if is_verbose_mode() or process.returncode != 0:
            # Fix any unsupported characters in print encoder.
            printable_stdout = stdout.encode(
                sys.stdout.encoding, 'backslashreplace'
            ).decode(sys.stdout.encoding)
            # Print the output instead of raising it, so that we get pretty
            # output. Most useful erroroutput from typescript / webpack is in
            # stdout and not stderr.
            print(printable_stdout)
            if process.returncode != 0:
                raise RuntimeError(
                    'Command \'%s\' failed' % (argv_string), stderr
                )
        return stdout
    except subprocess.CalledProcessError as e:
        print('Error in subprocess:')
        print(argv_string)
        print(e.stderr)
        raise e


# pylint: disable=dangerous-default-value
def execute_stdout(argv, env=os.environ):
    if is_verbose_mode():
        print(_redact_argv(argv))
        try:
            subprocess.check_call(argv, env=env)
        except subprocess.CalledProcessError as e:
            print(e.output)
            raise e
    else:
        execute(argv, env)
