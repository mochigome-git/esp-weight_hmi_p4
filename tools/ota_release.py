#!/usr/bin/env python3
"""Build the HMI firmware and publish it for OTA.

  1. takes the version from the git tag of the checked-out commit (v1.0.5 ->
     1.0.5), so the bucket, the screen and the GitHub release all agree,
  2. builds in build_ota/, without DEVICE_ID / MACHINE_ID, so that every HMI
     keeps its own ids,
  3. checks the version and the ids inside the .bin,
  4. uploads <OTA_DIR>/<OTA_DIR>-<version>.bin, then latest.json pointing at it.
The HMIs pick it up at their next check (<= 6 h) or on {"cmd":"ota_check"}.

Based on tools/ota_release.py in esp-ecm50-core. The difference: the version is
the GitHub release instead of "last one in the bucket + 1".

Run it from this repo in the ESP-IDF terminal (idf.py on PATH / IDF_PATH set),
with the AWS CLI installed and logged in once (aws configure). The keys stay in
your user folder; nothing secret belongs in this repo.

  git pull --tags                                # after creating the release
  python tools/ota_release.py --dry-run          # build + show, no upload
  python tools/ota_release.py                    # build + publish
  python tools/ota_release.py --list             # show what is published
  python tools/ota_release.py --version 1.0.6    # version without a git tag
"""
import argparse
import datetime
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import urllib.error
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONFIG_H = os.path.join(ROOT, "components", "weight_ota", "include", "weight_ota_config.h")
BUILD_DIR = "build_ota"
VERSION_RE = r"\d+\.\d+\.\d+"


def die(msg):
    print("ERROR: " + msg, file=sys.stderr)
    sys.exit(1)


def define(name):
    """String value of '#define NAME "value"' in weight_ota_config.h."""
    with open(CONFIG_H, encoding="utf-8") as f:
        m = re.search(r'^\s*#define\s+%s\s+"([^"]*)"' % name, f.read(), re.M)
    if not m or not m.group(1):
        die("%s is not set in %s" % (name, CONFIG_H))
    return m.group(1)


# ── Version ──────────────────────────────────────────────────
def git(*args):
    try:
        r = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True)
    except OSError:
        die("git not found")
    return r.stdout.strip() if r.returncode == 0 else ""


def tag_version():
    tags = [t[1:] for t in git("tag", "--points-at", "HEAD").splitlines()
            if re.fullmatch("v" + VERSION_RE, t)]
    if not tags:
        die("the checked-out commit has no release tag like v1.0.5. Create the release on "
            "GitHub, run 'git pull --tags' and retry, or pass --version X.Y.Z")
    return max(tags, key=lambda v: [int(x) for x in v.split(".")])


# ── Bucket (public read over HTTPS, upload with the AWS CLI) ─
def bucket_url():
    url = define("OTA_BUCKET_URL").rstrip("/")
    m = re.fullmatch(r"https://([a-z0-9.\-]+)\.s3[.\-]([a-z0-9\-]+\.)?amazonaws\.com", url)
    if not m:
        die("OTA_BUCKET_URL must look like https://<bucket>.s3.<region>.amazonaws.com "
            "(got '%s')" % url)
    return url, m.group(1)


def http(url, method="GET"):
    """Body bytes, or None on 404/403 (missing object in a public bucket)."""
    req = urllib.request.Request(url, headers={"Cache-Control": "no-cache"}, method=method)
    try:
        with urllib.request.urlopen(req, timeout=20) as r:
            return r.read()
    except urllib.error.HTTPError as e:
        if e.code in (403, 404):
            return None
        raise


def published(base, folder):
    body = http("%s/%s/latest.json" % (base, folder))
    if body is None:
        return None
    try:
        return json.loads(body)
    except ValueError:
        print("warning: %s/latest.json is not valid JSON" % folder, file=sys.stderr)
        return None


def find_aws():
    aws = shutil.which("aws")
    if not aws:
        die("AWS CLI not found. Install it and run 'aws configure' once.")
    return aws


def aws_cp(aws, src, dest, *extra):
    subprocess.run([aws, "s3", "cp", src, dest, "--only-show-errors", *extra], check=True)


# ── Build ────────────────────────────────────────────────────
def idf_cmd():
    exe = shutil.which("idf.py")
    if exe:
        return [exe]
    if os.environ.get("IDF_PATH"):
        return [sys.executable, os.path.join(os.environ["IDF_PATH"], "tools", "idf.py")]
    die("idf.py not found: run this from the ESP-IDF terminal")


def build(version):
    subprocess.run(idf_cmd() + ["-B", BUILD_DIR, "-DFW_VERSION=" + version,
                                "-DOTA_IMAGE=ON", "build"], cwd=ROOT, check=True)
    build_dir = os.path.join(ROOT, BUILD_DIR)
    with open(os.path.join(build_dir, "project_description.json"), encoding="utf-8") as f:
        return os.path.join(build_dir, json.load(f)["app_bin"])


def check_image(path, version):
    """Stop unless the image has this version and no unit's ids. Returns the project name."""
    with open(path, "rb") as f:
        data = f.read()
    if data[0] != 0xE9 or struct.unpack_from("<I", data, 32)[0] != 0xABCD5432:
        die("%s does not look like an ESP-IDF app image" % path)
    built = data[48:80].split(b"\0")[0].decode()
    if built != version:
        die("built image says version '%s', expected '%s'; delete %s and retry"
            % (built, version, BUILD_DIR))
    for name in ("DEVICE_ID", "MACHINE_ID"):
        id_file = os.path.join(ROOT, name)
        if not os.path.exists(id_file):
            continue
        with open(id_file, encoding="utf-8-sig") as f:
            unit_id = f.read().strip().strip('"').lower()
        if unit_id and unit_id.encode() in data.lower():
            die("the image contains this repo's %s and would give it to every HMI; "
                "delete %s and retry" % (name, BUILD_DIR))
    return data[80:112].split(b"\0")[0].decode()


# ── Main ─────────────────────────────────────────────────────
def main():
    p = argparse.ArgumentParser(description=__doc__.split("\n")[0],
                                formatter_class=argparse.RawDescriptionHelpFormatter,
                                epilog=__doc__.split("\n", 1)[1])
    p.add_argument("--version", help="X.Y.Z instead of the git tag")
    p.add_argument("--dry-run", action="store_true", help="build and show, upload nothing")
    p.add_argument("--force", action="store_true", help="publish this version again")
    p.add_argument("--list", action="store_true", help="show the published version")
    args = p.parse_args()

    base, bucket = bucket_url()
    folder = define("OTA_DIR")
    current = (published(base, folder) or {}).get("version")
    if args.list:
        print("%s %s" % (folder, current or "(nothing published yet)"))
        return

    if args.version and not re.fullmatch(VERSION_RE, args.version):
        die("--version must be X.Y.Z")
    version = args.version or tag_version()
    key = "%s/%s-%s.bin" % (folder, folder, version)
    print("=== %s: %s -> %s ===" % (folder, current or "(nothing published yet)", version))

    aws = None
    if not args.dry_run:
        aws = find_aws()
        # HEAD, not GET: the image is several MB
        if not args.force and http("%s/%s" % (base, key), "HEAD") is not None:
            die("%s is already in the bucket. HMIs that run %s will not install it again, so "
                "make a new release, or use --force to overwrite the file" % (key, version))

    rev = git("rev-parse", "--short", "HEAD")
    changed = git("status", "--porcelain", "--untracked-files=no")
    if changed:
        print("warning: uncommitted changes are included in this build:\n" + changed)

    bin_path = build(version)
    project = check_image(bin_path, version)
    manifest = {
        "version": version,
        "url": "%s/%s" % (base, key),
        "size": os.path.getsize(bin_path),
        "project": project,
        "git": (rev + ("-dirty" if changed else "")) if rev else None,
        "released": datetime.datetime.now(datetime.timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
    }
    print(json.dumps(manifest, indent=2))
    if args.dry_run:
        print("dry run: would upload s3://%s/%s, then %s/latest.json" % (bucket, key, folder))
        return

    # .bin first, latest.json last, so an HMI never sees a link to a missing file.
    aws_cp(aws, bin_path, "s3://%s/%s" % (bucket, key),
           "--content-type", "application/octet-stream")
    with tempfile.TemporaryDirectory() as tmp:
        path = os.path.join(tmp, "latest.json")
        with open(path, "w", encoding="utf-8") as f:
            json.dump(manifest, f, indent=2)
        aws_cp(aws, path, "s3://%s/%s/latest.json" % (bucket, folder),
               "--content-type", "application/json", "--cache-control", "no-cache")

    if (published(base, folder) or {}).get("version") != version:
        die("uploaded, but %s/latest.json does not read back as %s; is the folder "
            "public-read?" % (folder, version))
    print("published %s -> %s" % (version, manifest["url"]))


if __name__ == "__main__":
    try:
        main()
    except subprocess.CalledProcessError as e:
        die("'%s' failed (exit %d), see the output above"
            % (os.path.basename(e.cmd[0]), e.returncode))
    except urllib.error.URLError as e:
        die("can't reach the bucket: %s" % e.reason)
