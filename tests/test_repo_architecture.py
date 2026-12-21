#!/usr/bin/env python3
"""Unit & integration regression tests for verify_repo_architecture.py."""
from __future__ import annotations

from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools" / "verify"))
import verify_repo_architecture as vra  # noqa: E402


def git_run(cwd: Path, *args: str) -> str:
    r = subprocess.run(["git", *args], cwd=cwd, text=True, capture_output=True, check=True)
    return r.stdout.strip()


def seed_temp_repo(tmp: Path) -> Path:
    repo = tmp / "control_motor"
    for rel in (
        "AGENTS.md",
        "docs/PROJECT_OVERVIEW.md",
        "docs/SYSTEM_CONTRACTS.md",
        "docs/HARDWARE_CURRENT.md",
        "docs/milestones/MILESTONE_TEMPLATE.md",
        "docs/milestones/m11/README.md",
        "docs/milestones/m11/DEV_LOG.md",
    ):
        dst = repo / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(ROOT / rel, dst)
    git_run(repo, "init", "-q")
    git_run(repo, "config", "user.name", "Arch Test")
    git_run(repo, "config", "user.email", "arch@example.invalid")
    git_run(repo, "checkout", "-qb", "feature/m11-esp32-hmi-ai")
    git_run(repo, "add", ".")
    git_run(repo, "commit", "-qm", "seed baseline")
    return repo


def main() -> None:
    # 1. Structural check on the live repository must pass cleanly.
    live_errors = vra.check_tier1(ROOT) + vra.check_dev_log(
        ROOT, ROOT / "docs/milestones/m11/DEV_LOG.md"
    )
    assert not live_errors, f"Live repo failed structural checks: {live_errors}"

    with tempfile.TemporaryDirectory() as td:
        repo = seed_temp_repo(Path(td))
        base = git_run(repo, "rev-parse", "HEAD")

        # 2. Code change without updating DEV_LOG.md must be blocked.
        (repo / "firmware/esp32/HMI_V17_Xiaozhi/main").mkdir(parents=True, exist_ok=True)
        code_file = repo / "firmware/esp32/HMI_V17_Xiaozhi/main/dummy.cpp"
        code_file.write_text("int x = 1;\n", encoding="utf-8")
        git_run(repo, "add", ".")
        git_run(repo, "commit", "-qm", "code without dev_log")
        bad_head = git_run(repo, "git_sha") if False else git_run(repo, "rev-parse", "HEAD")
        errs = vra.verify_repo(repo, before=base, head=bad_head, branch="feature/m11-esp32-hmi-ai")
        assert any("without updating docs/milestones/m11/DEV_LOG.md" in e for e in errs), errs

        # 3. Adding R06 while leaving R05 in PENDING_USER_TEST must be blocked!
        dev_log = repo / "docs/milestones/m11/DEV_LOG.md"
        bad_append = (
            "\n## [M11-R06] Commit `HEAD` — Bad commit forgetting R05 feedback\n"
            "- **Cải tiến từ:** `M11-R05`\n"
            "- **Commit này làm gì / thay đổi gì:**\n  - test\n"
            "- **Kết quả thực tế (Phản hồi của người dùng):**\n"
            "  - Trạng thái: `PENDING_USER_TEST`\n"
        )
        code_file.write_text("int x = 2;\n", encoding="utf-8")
        dev_log.write_text(dev_log.read_text(encoding="utf-8") + bad_append, encoding="utf-8")
        git_run(repo, "add", ".")
        git_run(repo, "commit", "-qm", "forgot to close R05 feedback")
        unclosed_head = git_run(repo, "rev-parse", "HEAD")
        errs2 = vra.verify_repo(repo, before=bad_head, head=unclosed_head, branch="feature/m11-esp32-hmi-ai")
        assert any("prior revision left in PENDING_USER_TEST" in e for e in errs2), errs2

        # 4. Closing R05 with USER_TESTED + actual SHA before R06 passes cleanly!
        fixed_text = seed_text = (ROOT / "docs/milestones/m11/DEV_LOG.md").read_text(encoding="utf-8")
        fixed_text = fixed_text.replace(
            "## [M11-R05] Commit `HEAD` —",
            f"## [M11-R05] Commit `{base[:12]}` —",
        ).replace(
            "Trạng thái: `PENDING_USER_TEST`",
            "Trạng thái: `USER_TESTED`",
        )
        good_r06 = (
            "\n## [M11-R06] Commit `HEAD` — Follow-up after operator feedback recorded\n"
            f"- **Cải tiến từ:** `M11-R05` (`{base[:12]}`)\n"
            "- **Commit này làm gì / thay đổi gì:**\n  - Validated follow-up\n"
            "- **Kết quả thực tế (Phản hồi của người dùng):**\n"
            "  - Trạng thái: `PENDING_USER_TEST`\n"
        )
        code_file.write_text("int x = 3;\n", encoding="utf-8")
        dev_log.write_text(fixed_text + good_r06, encoding="utf-8")
        git_run(repo, "add", ".")
        git_run(repo, "commit", "-qm", "closed R05 and opened R06 properly")
        good_head = git_run(repo, "rev-parse", "HEAD")
        errs3 = vra.verify_repo(repo, before=unclosed_head, head=good_head, branch="feature/m11-esp32-hmi-ai")
        assert not errs3, f"Expected clean pass after closing R05, got: {errs3}"

    print("PASS: Tier-1 & Tier-2 repo architecture verifier blocks missing DEV_LOG and unclosed PENDING_USER_TEST")


if __name__ == "__main__":
    main()
