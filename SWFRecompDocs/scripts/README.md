# Maintenance Scripts

This directory contains utility scripts for maintaining the SWFRecompDocs repository.

## Available Scripts

### fix-markdown-formatting.sh

Fixes markdown formatting issues where consecutive lines starting with `**` (bold text or metadata fields) get merged into a single line by markdown viewers.

**Problem:**

Without blank lines between consecutive `**` lines, markdown renderers merge them into a single line.

For example, this problematic format:
```markdown
**Date:** 2025-11-01

**Repository:** SWFRecomp
```

Gets rendered as: "**Date:** 2025-11-01 **Repository:** SWFRecomp"

> **Note:** We can't show the actual problem in this README because the script automatically fixes it! The example above already has a blank line inserted between the fields.

**Solution:**

The script automatically inserts blank lines between consecutive `**` lines:

```markdown
**Date:** 2025-11-01

**Repository:** SWFRecomp
```

**Usage:**

```bash
# Run from anywhere in the repository
./scripts/fix-markdown-formatting.sh
```

**What it does:**

1. Scans all `.md` files in the repository
2. Identifies files with consecutive lines starting with `**`
3. Inserts blank lines between them
4. Creates `.bak` backup files before modifying
5. Reports which files were fixed

**When to use:**

- After adding or updating documentation with metadata fields
- When you notice metadata fields appearing on one line in the markdown viewer
- As a maintenance task to ensure all docs render properly

**Note:** The script creates backups with `.bak` extension. After verifying the changes look correct, you can remove them with:

```bash
find . -name '*.md.bak' -delete
```

### check_links.py

Checks the relative links in Markdown files: each target path must exist, and each `#anchor` must match a heading
in the target (GitHub's slug rules). External links are skipped. Exits 1 if any link is broken.

```bash
python3 SWFRecompDocs/scripts/check_links.py README.md SWFRecompDocs/README.md SWFRecompDocs/ARCHITECTURE.md
```

Added by repo-cleanup slice S5 (2026-11-28) for the root README, this index and `ARCHITECTURE.md`. Run it after
editing any of them.

### check_readme_figures.py

Checks the figures in the root README's "Headline results" section against
`ruffle-tests/results/RUFFLE_RESULTS_GRAPHICS.md`, which CI rewrites on every run: row counts (upstream, regression,
total) must match exactly, and the Pass / `ruffle_matched` / Failing shares must be within one percentage point. Exits 1
on any disagreement, printing each figure with the README value and the table value.

```bash
python3 SWFRecompDocs/scripts/check_readme_figures.py
```

Run it after merging a CI publish, and before committing an edit to that README section. Added on 2026-12-02, after
the README's table had drifted 2.5 points from the results.

## Adding New Scripts

When adding new maintenance scripts to this directory:

1. Make the script executable: `chmod +x scripts/your-script.sh`
2. Add usage comments at the top of the script
3. Update this README with documentation
4. Use relative paths so scripts work from any directory
5. Consider creating backups before modifying files
