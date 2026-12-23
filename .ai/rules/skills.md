# Skills

Skills are portable, tool-neutral instructions that both Claude Code and Codex can use.

## Where they live
- **Only in `.ai/skills/<name>/SKILL.md`** (plus any supporting files in the same folder). This is the single source of truth.
- **Never** put skill files in `.claude/`, `.codex/` or `.agents/`. Don't create symlinks from those folders to `.ai/skills` either. Agents find skills through `AGENTS.md` and `CLAUDE.md`.
- `AGENTS.md` and `CLAUDE.md` direct agents here. When the user types `/<name>` or `$<name>`, or says the skill's word, open `.ai/skills/<name>/SKILL.md` and follow it exactly. If the tool already lists the skill natively, use that; the content is identical.

## Format
- `SKILL.md` starts with YAML frontmatter containing at least `name` (matches the folder name, lowercase kebab-case) and `description` (what it does and when to use it, one or two sentences), then the instructions in Markdown.
- Use only frontmatter keys both tools accept (`name`, `description`). Keep tool-specific behaviour out; refer to capabilities, not product names.
- Keep skills short and specific. Reference repo files by relative path. Put long reference material in separate files beside `SKILL.md`.

## Writing and changing skills
- Only create or edit a skill when asked.
- Use the skill-creator skill of whichever tool you are running in (Claude: `skill-creator`; Codex: its own skill creator) to write the skill, but make it write into `.ai/skills/<name>/`, not into a tool directory. Move it if it landed elsewhere.
- Then validate (below), and list new skills in the table in `AGENTS.md`.

## Validating
Check that the frontmatter is valid YAML with `yq`. (`yq` is a YAML processor, like `jq` for YAML. It fails on invalid YAML but is not a full linter, so also check the required keys by eye.)

```sh
# frontmatter is the text between the first two --- lines
awk 'BEGIN{n=0} /^---$/{n++; next} n==1{print}' .ai/skills/<name>/SKILL.md | yq '.'
awk 'BEGIN{n=0} /^---$/{n++; next} n==1{print}' .ai/skills/<name>/SKILL.md | yq '.name, .description'
```
- Both `name` and `description` must be present and `name` must equal the folder name.
- If `yq` is not installed, say so; don't skip validation silently (`brew install yq`). Claude Code can also check a skills folder with `claude plugin validate .ai/skills`.
