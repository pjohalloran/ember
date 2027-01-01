# Portable skills

Skills live only in `.ai/skills/<name>/SKILL.md`, with any supporting files beside them. No copies or symlinks in `.claude/`, `.codex/` or `.agents/`. `AGENTS.md`/`CLAUDE.md` provide discovery.

When a user invokes a skill by `/name`, `$name` or its word, read and follow its entry point. Native listings may expose the same content.

## Editing

- Create/edit skills only when asked. Use the host's `skill-creator`, honoring the `.ai/skills/` location rather than its default directory.
- Frontmatter has only `name` and `description`; the name matches the lowercase kebab-case folder. Keep instructions short and portable; link supporting detail instead of repeating it.
- Validate frontmatter and register new skills in `AGENTS.md`. Keep each fact in one home.

## Validation

Use `yq` on the YAML between the first two `---` lines; check both required keys and the folder/name match. If `yq` is missing, report that rather than silently skipping validation.

```sh
awk 'BEGIN{n=0} /^---$/{n++; next} n==1{print}' .ai/skills/<name>/SKILL.md | yq '.'
```

Claude Code also offers `claude plugin validate .ai/skills`.
