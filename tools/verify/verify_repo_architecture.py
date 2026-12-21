#!/usr/bin/env python3
"""Enforce the 2-stage repository knowledge architecture and DEV_LOG causal chain.

Guarantees across sessions (M0 -> Mn):
1. Tier-1 project documents exist and retain core contracts & L0..L4 evidence map:
   AGENTS.md, docs/PROJECT_OVERVIEW.md, docs/SYSTEM_CONTRACTS.md,
   docs/HARDWARE_CURRENT.md, docs/milestones/MILESTONE_TEMPLATE.md.
2. Every milestone DEV_LOG.md follows the sequential R01 -> R02 -> ... -> Rn
   causal chain ("Cải tiến từ", "Commit này làm gì", "Kết quả thực tế"), and
   locks the assistant feedback rule: ONLY the latest entry Rn may remain in
   PENDING_USER_TEST; all prior entries R01..R(n-1) must be closed out with
   concrete operator feedback (USER_TESTED) or SUPERSEDED_BEFORE_FLASH.
3. Code/tool/workflow commits on an active milestone branch with DEV_LOG.md
   must update that milestone's DEV_LOG.md in the same push/commit range.
"""
from __future__ import annotations

import argparse
from pathlib import Path
import re
import subprocess
import sys

DEFAULT_REPO = Path(__file__).resolve().parents[2]
VALID_STATUSES = {"USER_TESTED", "SUPERSEDED_BEFORE_FLASH", "PENDING_USER_TEST"}


def git(repo: Path, *args: str) -> str:
    res = subprocess.run(
        ["git", "-C", str(repo), *args],
        capture_output=True,
        text=True,
        encoding="utf-8",
        check=True,
    )
    return res.stdout.strip()


def updated_code(path: str) -> bool:
    p = Path(path)
    if path.startswith(("Core/", "Drivers/", "Middlewares/", "Services/")) and p.suffix.lower() in {
        ".c", ".h", ".s", ".cpp", ".hpp", ".asm",
    }:
        return True
    if path.startswith("firmware/esp32/") and (
        p.suffix.lower() in {".ino", ".c", ".h", ".cpp", ".hpp", ".s", ".py", ".ps1", ".txt", ".yml", ".csv"}
        or p.name == "sdkconfig.defaults"
    ):
        return True
    if p.suffix.lower() in {".ioc", ".ld"}:
        return True
    if path.startswith(("tools/", "tests/")) and p.suffix.lower() in {".py", ".ps1", ".c", ".h", ".inc"}:
        return True
    if path.startswith(".github/workflows/") and p.suffix.lower() in {".yml", ".yaml"}:
        return True
    return False


def diff_files(repo: Path, before: str, head: str) -> set[str]:
    if not before or set(before) == {"0"}:
        before = git(repo, "rev-parse", f"{head}^")
    return set(git(repo, "diff", "--name-only", before, head).splitlines())


def check_tier1(repo: Path) -> list[str]:
    errors: list[str] = []
    required_keywords: dict[str, tuple[str, ...]] = {
        "AGENTS.md": ("PROJECT_OVERVIEW.md", "SYSTEM_CONTRACTS.md", "DEV_LOG.md", "control_motor", "L0", "L4"),
        "docs/PROJECT_OVERVIEW.md": ("L0", "L1", "L2", "L3", "L4", "M0", "M6", "M8", "M9", "M10", "M11"),
        "docs/SYSTEM_CONTRACTS.md": ("STOP", "0xB0420F13", "SRAM2", "I2C_NUM_0", "H1,"),
        "docs/HARDWARE_CURRENT.md": ("STM32", "AS5600", "USART2"),
        "docs/milestones/MILESTONE_TEMPLATE.md": ("DEV_LOG.md", "PENDING_USER_TEST", "USER_TESTED"),
    }
    for rel, keywords in required_keywords.items():
        f = repo / rel
        if not f.is_file():
            errors.append(f"missing Tier-1 architecture file: {rel}")
            continue
        text = f.read_text(encoding="utf-8")
        for kw in keywords:
            if kw not in text:
                errors.append(f"{rel} is missing required contract marker: {kw!r}")
    return errors


HEADER_RE = re.compile(
    r"^##\s+\[(M(\d+)-R(\d+))\]\s+Commit\s+`([0-9a-f]{7,40}|HEAD)`\s+—\s+.+$",
    re.MULTILINE,
)


def check_dev_log(repo: Path, dev_log_path: Path) -> list[str]:
    errors: list[str] = []
    rel = dev_log_path.relative_to(repo).as_posix()
    milestone_dir = dev_log_path.parent
    readme = milestone_dir / "README.md"
    if not readme.is_file():
        errors.append(f"missing sibling README.md for {rel}")
    else:
        rtext = readme.read_text(encoding="utf-8")
        if "Bench & Flash Reality" not in rtext and "Hiện trạng Bàn Test" not in rtext:
            errors.append(f"{readme.relative_to(repo).as_posix()} must include 'Hiện trạng Bàn Test (Bench & Flash Reality)'")

    content = dev_log_path.read_text(encoding="utf-8")
    matches = list(HEADER_RE.finditer(content))
    if not matches:
        errors.append(f"{rel} has no valid '## [MXX-R01] Commit `<sha>` — ...' entries")
        return errors

    expected_m_num = milestone_dir.name.lstrip("mM")
    prev_step_id = ""
    for idx, match in enumerate(matches):
        step_id, m_num, r_num_str, commit_tok = match.groups()
        r_num = int(r_num_str)
        is_last = idx == len(matches) - 1
        start = match.end()
        end = matches[idx + 1].start() if not is_last else len(content)
        body = content[start:end]

        if int(m_num) != int(expected_m_num):
            errors.append(f"{rel}: entry {step_id} disagrees with folder {milestone_dir.name}")
        if r_num != idx + 1:
            errors.append(f"{rel}: expected sequential revision R{idx + 1:02d}, found {step_id}")

        for marker in (
            "- **Cải tiến từ:**",
            "- **Commit này làm gì / thay đổi gì:**",
            "- **Kết quả thực tế (Phản hồi của người dùng):**",
        ):
            if marker not in body:
                errors.append(f"{rel} [{step_id}]: missing required section {marker!r}")

        if idx >= 1 and prev_step_id not in body:
            errors.append(
                f"{rel} [{step_id}]: causal chain broken — must reference previous revision {prev_step_id}"
            )

        st_match = re.search(r"Trạng thái:\s*`([A-Z_]+)`", body)
        if not st_match:
            errors.append(f"{rel} [{step_id}]: missing 'Trạng thái: `<STATUS>`'")
        else:
            status = st_match.group(1)
            if status not in VALID_STATUSES:
                errors.append(f"{rel} [{step_id}]: invalid status {status!r} (allowed: {sorted(VALID_STATUSES)})")
            if not is_last:
                if status == "PENDING_USER_TEST":
                    errors.append(
                        f"{rel} [{step_id}]: prior revision left in PENDING_USER_TEST! "
                        "Record operator feedback (USER_TESTED) or SUPERSEDED_BEFORE_FLASH before adding a newer revision."
                    )
                if commit_tok == "HEAD":
                    errors.append(
                        f"{rel} [{step_id}]: prior revision still has placeholder Commit `HEAD`; stamp its actual Git SHA."
                    )
            if status == "USER_TESTED":
                for req_feedback in ("Được gì", "Không được gì"):
                    if req_feedback not in body:
                        errors.append(f"{rel} [{step_id}]: USER_TESTED entry must document both 'Được gì' and 'Không được gì'")

        prev_step_id = step_id

    return errors


def active_milestone_folder(repo: Path, branch: str) -> str | None:
    if not branch:
        try:
            branch = git(repo, "rev-parse", "--abbrev-ref", "HEAD")
        except subprocess.CalledProcessError:
            branch = ""
    m = re.search(r"(?:^|[/_-])m(\d+)(?=$|[/_-])", branch, flags=re.IGNORECASE)
    if not m:
        return None
    num = int(m.group(1))
    return f"m{num:02d}"


def verify_repo(repo: Path, before: str = "", head: str = "HEAD", branch: str = "") -> list[str]:
    errors = check_tier1(repo)
    milestones_root = repo / "docs" / "milestones"
    dev_logs = sorted(milestones_root.glob("m*/DEV_LOG.md")) if milestones_root.is_dir() else []
    if not dev_logs:
        errors.append("no milestone DEV_LOG.md found under docs/milestones/m*/")
    for dl in dev_logs:
        errors.extend(check_dev_log(repo, dl))

    m_folder = active_milestone_folder(repo, branch)
    if m_folder:
        m_num = int(m_folder[1:])
        expected_dl = repo / "docs" / "milestones" / m_folder / "DEV_LOG.md"
        if m_num >= 11 and not expected_dl.is_file():
            errors.append(f"active branch targets {m_folder} but {expected_dl.relative_to(repo).as_posix()} is missing")
        if expected_dl.is_file():
            try:
                changed = diff_files(repo, before, head)
            except subprocess.CalledProcessError as exc:
                errors.append(f"cannot inspect git diff for DEV_LOG gate: {exc}")
                changed = set()
            code_touched = sorted(x for x in changed if updated_code(x))
            rel_dl = expected_dl.relative_to(repo).as_posix()
            if code_touched and rel_dl not in changed:
                errors.append(
                    f"code/tool/workflow changed ({', '.join(code_touched)}) without updating {rel_dl}"
                )
    return errors


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--repo", default=str(DEFAULT_REPO), help="Repository root")
    ap.add_argument("--before", default="", help="Previous commit SHA")
    ap.add_argument("--head", default="HEAD", help="Target commit SHA")
    ap.add_argument("--branch", default="", help="Branch name override")
    args = ap.parse_args()

    repo = Path(args.repo).resolve()
    errors = verify_repo(repo, before=args.before, head=args.head, branch=args.branch)
    if errors:
        for err in errors:
            print(f"FAIL: {err}", file=sys.stderr)
        return 1
    print("PASS: Tier-1 repository overview, system contracts, and hardware map verified")
    print("PASS: Milestone DEV_LOG causal chain & assistant feedback close-out verified")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
