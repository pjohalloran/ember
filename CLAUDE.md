# ember: agent instructions

ember is a hobby C++ game engine. All rules and skills live in `.ai/` so every agent (Claude Code, Codex, others) uses the same ones. `AGENTS.md` carries the same entry point for other tools.

Rules (imported in full):
@.ai/rules/00-overview.md
@.ai/rules/roadmap.md
@.ai/rules/opengl-loader.md
@.ai/rules/build-and-test.md
@.ai/rules/code-style.md
@.ai/rules/dependencies.md
@.ai/rules/gameframework-port.md
@.ai/rules/tooling.md
@.ai/rules/skills.md
@.ai/rules/git-and-safety.md

Non-negotiables: read-only git is fine without asking, anything that writes (commit, push, PR) only when explicitly requested; `src/thirdparty/` (never edit or format it) and `gameframework` are read-only; no exceptions or RTTI in new code, C++14 only; document what exists, mark planned work as upcoming; never invent facts or commands.

Skills: portable folders in `.ai/skills/<name>/SKILL.md` only (never in `.claude/`, `.codex/` or `.agents/`; see `.ai/rules/skills.md`). Skill: `style-changes` (`.ai/skills/style-changes/SKILL.md`), run it after every completed code change.
