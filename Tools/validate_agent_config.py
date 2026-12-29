#!/usr/bin/env python3
"""Validate Copilot agent profiles, repository instructions, workflow YAML, and local Markdown links."""

import json
import pathlib
import re
import shutil
import subprocess
import sys
from urllib.parse import unquote, urlsplit

ROOT = pathlib.Path(__file__).resolve().parent.parent
GITHUB = ROOT / ".github"
ERRORS = []


def load_yaml(text, source):
    try:
        import yaml

        return yaml.load(text, Loader=yaml.BaseLoader)
    except ImportError:
        ruby = shutil.which("ruby")
        if not ruby:
            raise RuntimeError("YAML validation requires PyYAML or Ruby/Psych")
        result = subprocess.run(
            [
                ruby,
                "-rjson",
                "-ryaml",
                "-e",
                "puts JSON.generate(YAML.safe_load(STDIN.read, aliases: false))",
            ],
            input=text,
            text=True,
            capture_output=True,
            check=False,
        )
        if result.returncode:
            raise ValueError(result.stderr.strip() or f"invalid YAML: {source}")
        return json.loads(result.stdout)
    except Exception as error:
        if isinstance(error, RuntimeError):
            raise
        raise ValueError(f"{source}: {error}") from error


def read_text(path):
    try:
        return path.read_text(encoding="utf-8")
    except OSError as error:
        ERRORS.append(f"{path.relative_to(ROOT)}: cannot read file: {error}")
        return ""


def validate_agent_profiles():
    required = {
        "omniroute": "OmniRoute",
        "unreal-builder": "Unreal Builder",
        "gameplay": "Gameplay",
        "qa-validator": "QA Validator",
    }
    allowed_tools = {"read", "search", "edit", "execute"}
    for filename, expected_name in required.items():
        path = GITHUB / "agents" / f"{filename}.agent.md"
        text = read_text(path)
        match = re.match(r"\A---\r?\n(.*?)\r?\n---(?:\r?\n|$)", text, re.DOTALL)
        if not match:
            ERRORS.append(f"{path.relative_to(ROOT)}: missing YAML frontmatter")
            continue
        if not text[match.end() :].strip():
            ERRORS.append(f"{path.relative_to(ROOT)}: agent instructions must not be empty")
        try:
            metadata = load_yaml(match.group(1), path)
        except (ValueError, RuntimeError) as error:
            ERRORS.append(f"{path.relative_to(ROOT)}: invalid frontmatter: {error}")
            continue
        if not isinstance(metadata, dict):
            ERRORS.append(f"{path.relative_to(ROOT)}: frontmatter must be a mapping")
            continue
        if metadata.get("name") != expected_name:
            ERRORS.append(f"{path.relative_to(ROOT)}: name must be {expected_name!r}")
        if not isinstance(metadata.get("description"), str) or not metadata["description"].strip():
            ERRORS.append(f"{path.relative_to(ROOT)}: description must be a non-empty string")
        tools = metadata.get("tools")
        if (
            not isinstance(tools, list)
            or not tools
            or any(not isinstance(tool, str) or tool not in allowed_tools for tool in tools)
        ):
            ERRORS.append(
                f"{path.relative_to(ROOT)}: tools must be a non-empty list from {sorted(allowed_tools)}"
            )
        if filename == "qa-validator" and isinstance(tools, list) and "edit" in tools:
            ERRORS.append(f"{path.relative_to(ROOT)}: QA Validator must remain read-only")


def validate_instructions():
    path = GITHUB / "muse-instructions.md"
    text = read_text(path).casefold()
    required_phrases = (
        "ue 5.5",
        "android",
        "apk",
        "zip",
        ".uasset",
        "checksum",
        "migrasi",
        "data-driven",
        "localization id",
        "budget",
        "tools/validate_project.py",
        "scripts/editor/validate_data.py",
        "tools/validate_agent_config.py",
    )
    for phrase in required_phrases:
        if phrase not in text:
            ERRORS.append(f"{path.relative_to(ROOT)}: missing required instruction {phrase!r}")
    if "tahap agent" not in text or "build development editor" not in text:
        ERRORS.append(f"{path.relative_to(ROOT)}: phase ordering must put the agent before Unreal build")


def validate_yaml_files():
    paths = sorted(GITHUB.rglob("*.yml")) + sorted(GITHUB.rglob("*.yaml"))
    for path in paths:
        text = read_text(path)
        try:
            load_yaml(text, path)
        except (ValueError, RuntimeError) as error:
            ERRORS.append(f"{path.relative_to(ROOT)}: invalid YAML: {error}")

    path = GITHUB / "workflows" / "copilot-setup-steps.yml"
    try:
        workflow = load_yaml(read_text(path), path)
    except (ValueError, RuntimeError):
        return
    if not isinstance(workflow, dict):
        ERRORS.append(f"{path.relative_to(ROOT)}: workflow must be a mapping")
        return
    triggers = workflow.get("on", workflow.get(True, workflow.get("true")))
    if not isinstance(triggers, dict) or not {"workflow_dispatch", "push", "pull_request"} <= set(triggers):
        ERRORS.append(f"{path.relative_to(ROOT)}: expected dispatch, push, and pull_request triggers")
    jobs = workflow.get("jobs")
    job = jobs.get("copilot-setup-steps") if isinstance(jobs, dict) else None
    if isinstance(jobs, dict) and set(jobs) != {"copilot-setup-steps"}:
        ERRORS.append(f"{path.relative_to(ROOT)}: setup workflow must contain only copilot-setup-steps")
    if not isinstance(job, dict):
        ERRORS.append(f"{path.relative_to(ROOT)}: required copilot-setup-steps job is missing")
        return
    if job.get("permissions") != {"contents": "read"}:
        ERRORS.append(f"{path.relative_to(ROOT)}: setup job must have contents: read only")
    steps = job.get("steps")
    if not isinstance(steps, list):
        ERRORS.append(f"{path.relative_to(ROOT)}: setup job must define steps")
        return
    uses = {step.get("uses") for step in steps if isinstance(step, dict)}
    if "actions/checkout@v4" not in uses or "actions/setup-python@v5" not in uses:
        ERRORS.append(f"{path.relative_to(ROOT)}: checkout and setup-python steps are required")
    run_text = "\n".join(
        step["run"]
        for step in steps
        if isinstance(step, dict) and isinstance(step.get("run"), str)
    )
    for command in (
        "python3 Tools/validate_project.py",
        "python3 Scripts/Editor/validate_data.py",
        "python3 Tools/validate_agent_config.py",
    ):
        if command not in run_text:
            ERRORS.append(f"{path.relative_to(ROOT)}: setup workflow must run {command!r}")
    if "${{ secrets." in read_text(path):
        ERRORS.append(f"{path.relative_to(ROOT)}: setup workflow must not reference secrets")


def validate_markdown_links():
    markdown_files = sorted(GITHUB.rglob("*.md"))
    markdown_files.extend(
        path
        for path in (
            ROOT / "README.md",
            ROOT / "Docs" / "TAHAP16_OMNIROUTE.md",
            ROOT / "Docs" / "TAHAP19_QA_RILIS.md",
        )
        if path.is_file()
    )
    link_pattern = re.compile(r"!?\[[^\]]*\]\(([^)]+)\)")
    for path in markdown_files:
        for target in link_pattern.findall(read_text(path)):
            target = target.strip().split(maxsplit=1)[0].strip("<>")
            parsed = urlsplit(target)
            if parsed.scheme or parsed.netloc or not parsed.path:
                continue
            local_path = (path.parent / unquote(parsed.path)).resolve()
            if not local_path.exists():
                ERRORS.append(
                    f"{path.relative_to(ROOT)}: broken local document link {target!r}"
                )


def main():
    validate_agent_profiles()
    validate_instructions()
    validate_yaml_files()
    validate_markdown_links()
    print("Agent configuration: " + ("OK" if not ERRORS else "FAILED"))
    for error in ERRORS:
        print("ERROR:", error)
    return 1 if ERRORS else 0


if __name__ == "__main__":
    sys.exit(main())
