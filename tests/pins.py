#!/usr/bin/env python3
#
# Copyright 2026 Andreas Burnickl
# SPDX-License-Identifier: GPL-3.0-or-later
"""Checks template/tools/pins.py against a GitHub of its own, a server on this machine.

A tool of a Dockerfile moves to the newest release a week old, neither a draft nor a
pre-release nor one of the last week, its version without the tag's v, and with --fix its
checksums are those of the files the comment names, downloaded, the line ends of the file kept;
without --fix it is reported and the file left alone. A tag of a URL, with .git# or in
/releases/download/, moves the same way and keeps its v, and a download's name moves with it,
with the v or without; a commit moves to the newest commit a week old, one GitHub does not know as well. The newest is the one
published last, but a pin never moves to a lower version: not back from a newer line to a fix of
an older one published after it, while a release candidate moves to its release, a version to
its later build -1, and a stray tag of a date among the versions is not taken. Only the download's name moves, not a
version in the URL before it. A pin newer than that, moved by hand, stays, and one at it is reported as pinned. The
API is asked with the token of GITHUB_TOKEN, a download without it. A comment that is not a pin,
a pin of no line or of a line that is none, files that do not match the checksums, a repository
without a release a week old, a file or a download the release does not have, an answer that is no JSON and an answer of
500 each end in
a message, not a traceback, and leave every file as it was, a good one given beside it as well.
Without a file there is nothing to check.

Usage:
  tests/pins.py
"""

import datetime
import hashlib
import json
import os
import subprocess
import sys
import tempfile
import threading
import urllib.parse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "template" / "tools" / "pins.py"
TOKEN = "a-token"
NOW = datetime.datetime.now(datetime.timezone.utc)


def ago(days: float) -> str:
    return (NOW - datetime.timedelta(days=days)).strftime("%Y-%m-%dT%H:%M:%SZ")


FILES = {
    "tool_2.0.0_amd64.tar.gz": b"the amd64 build of 2.0.0",
    "tool_2.0.0_arm64.tar.gz": b"the arm64 build of 2.0.0",
}


def release(tag: str, days: float, draft: bool = False, prerelease: bool = False,
            assets: tuple[str, ...] = ()) -> dict:
    return {"tag_name": tag, "draft": draft, "prerelease": prerelease, "published_at": ago(days),
            "assets": [{"name": name} for name in assets]}


RELEASES = {
    "o/tool": [
        release("v2.1.0", 1),
        release("v2.0.1-rc1", 9, prerelease=True),
        release("v2.0.2", 9, draft=True),
        release("v2.0.0", 8, assets=(*FILES, "archive.zip", "tool-v2.0.0.zip", "tool-2.0.0.zip")),
        release("v1.0.0", 100),
    ],
    "o/lib": [release("v3.1.0", 2), release("v3.0.0", 20), release("v1.0.0", 200)],
    "o/new": [release("v1.0.0", 1)],
    # A fix of the older line published after the newer one, as ArduinoJson's 6.21 after 7.0.
    "o/lines": [release("v6.21.5", 20), release("v7.0.0", 27), release("v6.0.0", 300)],
    # A release candidate GitHub does not mark as a pre-release, before the final release.
    "o/rc": [release("v2.0.0", 10), release("v2.0.0-rc1", 20)],
    # A stray tag of a date among the versions, and a later build of one, as of
    # pioarduino/platform-espressif32.
    "o/stray": [release("55.03.312-1", 8), release("55.03.312", 10), release("2024.07.00", 700),
                release("55.03.311", 90)],
}
COMMITS = {
    "o/platform": [("c3" * 20, 1), ("c2" * 20, 10), ("c1" * 20, 50)],
}


class GitHub(BaseHTTPRequestHandler):
    """The API's answers for the repositories above, and the files of their releases."""

    seen: list[tuple[str, str | None]] = []

    def log_message(self, *args) -> None:
        pass

    def answer(self, status: int, body: bytes) -> None:
        self.send_response(status)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def json(self, value) -> None:
        self.answer(200, json.dumps(value).encode())

    def do_GET(self) -> None:
        url = urllib.parse.urlsplit(self.path)
        query = urllib.parse.parse_qs(url.query)
        parts = url.path.strip("/").split("/")
        GitHub.seen.append((url.path, self.headers.get("Authorization")))
        base = f"http://127.0.0.1:{self.server.server_port}"
        if parts[0] == "files" and parts[1] in FILES:
            self.answer(200, FILES[parts[1]])
            return
        if parts[0] != "repos" or len(parts) < 4:
            self.answer(404, b"{}")
            return
        repository = f"{parts[1]}/{parts[2]}"
        if repository == "o/broken":
            self.answer(500, b"{}")
            return
        if repository == "o/html":
            self.answer(200, b"<html>a proxy's page</html>")
            return
        releases = [dict(r, assets=[dict(a, browser_download_url=f"{base}/files/{a['name']}")
                                    for a in r["assets"]])
                    for r in RELEASES.get(repository, [])]
        commits = [{"sha": sha, "commit": {"committer": {"date": ago(days)}}}
                   for sha, days in COMMITS.get(repository, [])]
        if parts[3:] == ["releases"]:
            self.json(releases)
        elif parts[3:5] == ["releases", "tags"]:
            found = [r for r in releases if r["tag_name"] == parts[5]]
            self.json(found[0]) if found else self.answer(404, b"{}")
        elif parts[3:] == ["commits"]:
            until = query["until"][0]
            self.json([c for c in commits if c["commit"]["committer"]["date"] <= until][:1])
        elif parts[3] == "commits":
            found = [c for c in commits if c["sha"] == parts[4]]
            # GitHub's answer for a commit it does not know.
            self.json(found[0]) if found else self.answer(422, b"{}")
        else:
            self.answer(404, b"{}")


def run(port: int, *args: str) -> subprocess.CompletedProcess:
    environment = dict(os.environ, GITHUB_API_URL=f"http://127.0.0.1:{port}", GITHUB_TOKEN=TOKEN)
    return subprocess.run([sys.executable, str(SCRIPT), *args], capture_output=True, text=True,
                          env=environment, check=False)


def expect(errors: list[str], case: str, result: subprocess.CompletedProcess, status: int) -> None:
    if result.returncode != status:
        errors.append(f"{case}: ended with {result.returncode}, not {status}: "
                      f"{result.stdout}{result.stderr}")
    elif "Traceback" in result.stderr:
        errors.append(f"{case}: ended in a traceback, not a message: {result.stderr}")


def sha(name: str) -> str:
    return hashlib.sha256(FILES[name]).hexdigest()


TOOL = ("# pin: release o/tool amd64=tool_{{version}}_amd64.tar.gz "
        "arm64=tool_{{version}}_arm64.tar.gz\r\n"
        "ARG TOOL_VERSION={version}\r\n"
        "ARG TOOL_SHA256_AMD64=old\r\n"
        "ARG TOOL_SHA256_ARM64=old\r\n"
        "RUN true\r\n")
INI = """[env:board]
; pin: commit o/platform
platform = https://example.org/platform.git#{platform}
; pin: release o/tool
board_url = https://example.org/o/tool/releases/download/{download}/archive.zip
lib_deps =
    ; pin: release o/lib
    https://example.org/lib.git#{lib}
"""


def moved_cases(work: Path, port: int) -> list[str]:
    errors = []
    dockerfile = work / "Dockerfile"
    dockerfile.write_bytes(TOOL.format(version="1.0.0").encode())
    before = dockerfile.read_bytes()
    result = run(port, str(dockerfile))
    expect(errors, "a tool behind, without --fix", result, 1)
    if "1.0.0 -> 2.0.0" not in result.stdout or dockerfile.read_bytes() != before:
        errors.append(f"a tool behind, without --fix: {result.stdout!r}, or the file changed")

    GitHub.seen.clear()
    expect(errors, "a tool behind, with --fix", run(port, "--fix", str(dockerfile)), 0)
    wanted = (TOOL.format(version="2.0.0")
              .replace("AMD64=old", f"AMD64={sha('tool_2.0.0_amd64.tar.gz')}")
              .replace("ARM64=old", f"ARM64={sha('tool_2.0.0_arm64.tar.gz')}"))
    if dockerfile.read_bytes() != wanted.encode():
        errors.append(f"a tool behind, with --fix: wrote {dockerfile.read_bytes()!r}")
    api = [token for path, token in GitHub.seen if path.startswith("/repos/")]
    downloads = [token for path, token in GitHub.seen if path.startswith("/files/")]
    if not api or any(token != f"Bearer {TOKEN}" for token in api):
        errors.append(f"the API was asked without the token: {GitHub.seen}")
    if len(downloads) != 2 or any(downloads):
        errors.append(f"the files were not downloaded twice, without the token: {GitHub.seen}")

    ini = work / "platformio.ini"
    ini.write_text(INI.format(platform="c1" * 20, download="v1.0.0", lib="v2.0.0"))
    expect(errors, "URLs behind, with --fix", run(port, "--fix", str(ini)), 0)
    wanted = INI.format(platform="c2" * 20, download="v2.0.0", lib="v3.0.0")
    if ini.read_text() != wanted:
        errors.append(f"URLs behind, with --fix: wrote {ini.read_text()!r}")

    # A commit GitHub does not know, as one a rewritten history dropped.
    ini.write_text(INI.format(platform="de" * 20, download="v2.0.0", lib="v3.0.0"))
    expect(errors, "a commit GitHub does not know", run(port, "--fix", str(ini)), 0)
    if ini.read_text() != wanted:
        errors.append(f"a commit GitHub does not know: wrote {ini.read_text()!r}")

    for case, text in {
        "pins at the newest a week old": INI.format(platform="c2" * 20, download="v2.0.0",
                                                    lib="v3.0.0"),
        "pins moved ahead by hand": INI.format(platform="c3" * 20, download="v2.1.0",
                                               lib="v3.1.0"),
    }.items():
        ini.write_text(text)
        result = run(port, "--fix", str(ini))
        expect(errors, case, result, 0)
        if ini.read_text() != text or result.stdout.count(", as pinned") != 3:
            errors.append(f"{case}: {result.stdout!r}, or the file changed")
    dockerfile.write_bytes(TOOL.format(version="2.1.0").encode())
    before = dockerfile.read_bytes()
    expect(errors, "a tool moved ahead by hand", run(port, "--fix", str(dockerfile)), 0)
    if dockerfile.read_bytes() != before:
        errors.append("a tool moved ahead by hand: moved back")

    for case, (held, wanted) in {
        "a fix of an older line, from below": ("v6.0.0", "v6.21.5"),
        "a fix of an older line, from above": ("v7.0.0", "v7.0.0"),
        "a release candidate before its release": ("v2.0.0-rc1", "v2.0.0"),
        "a stray tag among the versions": ("55.03.311", "55.03.312-1"),
        "a later build of a version": ("55.03.312", "55.03.312-1"),
    }.items():
        repository = ("o/rc" if "candidate" in case else
                      "o/stray" if "stray" in case or "build" in case else "o/lines")
        ini.write_text(f"; pin: release {repository}\nurl = https://example.org/x.git#{held}\n")
        expect(errors, case, run(port, "--fix", str(ini)), 0)
        if not ini.read_text().endswith(f"#{wanted}\n"):
            errors.append(f"{case}: wrote {ini.read_text()!r}, not #{wanted}")

    for case, (held, wanted) in {
        "a download named with the tag": ("v1.0.0/tool-v1.0.0.zip", "v2.0.0/tool-v2.0.0.zip"),
        "a download named with the version": ("v1.0.0/tool-1.0.0.zip", "v2.0.0/tool-2.0.0.zip"),
    }.items():
        # The version in the URL before the download as well, which stays.
        ini.write_text(f"; pin: release o/tool\nu = https://e.org/v1.0.0/releases/download/{held}\n")
        expect(errors, case, run(port, "--fix", str(ini)), 0)
        if not ini.read_text().endswith(f"/v1.0.0/releases/download/{wanted}\n"):
            errors.append(f"{case}: wrote {ini.read_text()!r}, not {wanted}")
    expect(errors, "no file", run(port), 0)
    return errors


def refused_cases(work: Path, port: int) -> list[str]:
    errors = []
    good = work / "good.ini"
    good_text = INI.format(platform="c1" * 20, download="v1.0.0", lib="v2.0.0")
    refused = {
        "a source that is none": "; pin: latest o/lib\nurl = https://example.org/lib.git#v1\n",
        "a repository that is none": "; pin: release lib\nurl = https://example.org/lib.git#v1\n",
        "a file that is no <arch>=<file>": TOOL.format(version="1.0.0").replace(
            "arm64=", "arm64"),
        "a pin of no line": "; pin: release o/lib\n",
        "a pin of a line that is none": "; pin: release o/lib\nname = lib\n",
        "a URL with two refs": "; pin: release o/lib\nu = a.git#v1 b.git#v2\n",
        "files on a URL": "; pin: release o/lib amd64=x\nurl = https://example.org/lib.git#v1\n",
        "a tool of a commit": "# pin: commit o/platform\nARG TOOL_VERSION=1\n",
        "a download of a commit":
            "; pin: commit o/platform\nu = https://e.org/releases/download/v1/a.zip\n",
        "files without their checksums": TOOL.format(version="1.0.0").replace(
            "ARG TOOL_SHA256_ARM64=old\r\n", ""),
        "a repository without a release a week old":
            "; pin: release o/new\nurl = https://example.org/new.git#v0\n",
        "a file the release does not have": TOOL.format(version="1.0.0").replace(
            "arm64=tool_", "arm64=other_"),
        "a download the release does not have":
            "; pin: release o/tool\nu = https://e.org/releases/download/v1.0.0/gone.zip\n",
        "an answer that is no JSON":
            "; pin: release o/html\nurl = https://example.org/h.git#v1\n",
        "an answer of 500": "; pin: release o/broken\nurl = https://example.org/b.git#v1\n",
    }
    for case, text in refused.items():
        good.write_text(good_text)
        bad = work / "bad"
        bad.write_bytes(text.encode())
        result = run(port, "--fix", str(good), str(bad))
        expect(errors, case, result, 1)
        if good.read_text() != good_text or bad.read_bytes() != text.encode():
            errors.append(f"{case}: changed a file")
        if "pins.py: " not in result.stderr:
            errors.append(f"{case}: said nothing: {result.stderr!r}")
    return errors


def main() -> int:
    server = ThreadingHTTPServer(("127.0.0.1", 0), GitHub)
    threading.Thread(target=server.serve_forever, daemon=True).start()
    try:
        with tempfile.TemporaryDirectory() as work:
            port = server.server_port
            errors = moved_cases(Path(work), port) + refused_cases(Path(work), port)
    finally:
        server.shutdown()
    for error in errors:
        print(error, file=sys.stderr)
    if errors:
        return 1
    print("pins: all cases pass")
    return 0


if __name__ == "__main__":
    sys.exit(main())
