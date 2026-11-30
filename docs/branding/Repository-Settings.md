# Repository administration · maintainer only

The GitHub Wiki and main protection are actual repository settings, not features that can be installed by committing Markdown files. This directory provides a manual, opt-in local maintainer script; it is not invoked by CI, and does not change workflows.

## 1. Protect both main branches

Open [NovaCore branch settings](https://github.com/YoungJibbit95/Novacore-Engine/settings/branches) and [Nemisis branch settings](https://github.com/YoungJibbit95/Nemisis/settings/branches). Create a classic rule for `main`:

- Require a pull request before merging, passing status checks and resolved conversations.
- Disallow force pushes and deletions, including administrator bypass.
- Use zero required reviewers initially if only one owner can approve; switch to one independent approval when another reviewer is available. Never approve your own change to simulate an independent review.
- Select the existing, unconditionally triggered checks listed below. Keep strict up-to-date checking off initially to avoid unnecessary repeated rebuilds in the parallel studio workflow. Enable it later if integration requires it.

| NovaCore | Nemisis |
| :--- | :--- |
| Ubuntu Clang | Ubuntu Clang |
| Windows MSVC | Windows MSVC |
| Jolt Ubuntu Clang | Jolt / Ubuntu Clang |
| Jolt Windows MSVC | Jolt / Windows MSVC |
| — | Native UI / Ubuntu Clang |
| — | Native UI / Windows MSVC |

Do **not** make the path-filtered NovaCore native-editor smoke globally required: it does not run on every PR. Require its successful result in relevant editor/renderer changes through the existing integration workflow.

Optional PowerShell helper (requires GitHub CLI already authenticated with repository administration write permission):

```powershell
# Preview the proposed settings; no writes
.\docs\branding\Apply-GitHub-Settings.ps1 -ProtectMain
# Apply after reviewing the output and current check names
.\docs\branding\Apply-GitHub-Settings.ps1 -ProtectMain -Apply
```

The script refuses to replace existing protection or rulesets. Use `-RequireIndependentReview` only when an independent reviewer can actually approve. Check the GitHub Settings page after applying.

## 2. Publish the native NovaCore Wiki

Open the [actual Wiki tab](https://github.com/YoungJibbit95/Novacore-Engine/wiki). If no page exists, create its first Home page through GitHub. Keep Wiki editing restricted to collaborators.

After merging the design PR, update a clean local engine checkout to the integrated main revision. The local script clones the actual wiki Git repository, converts handbook links to native Wiki URLs, and copies managed pages only. It does not remove other pages or force-push.

```powershell
# Preview, including replacement of the initial placeholder Home page
.\docs\branding\Apply-GitHub-Settings.ps1 -PublishWiki -ReplaceWikiPages
# Inspect the printed checkout's staged diff; then explicitly publish
.\docs\branding\Apply-GitHub-Settings.ps1 -PublishWiki -ReplaceWikiPages -Apply
```

Use `-ReplaceWikiPages` only after checking that existing pages with matching names may be replaced. The separate Wiki uses the authenticated Git client; log in normally first. If the wiki does not clone, initialize it in the browser and verify permissions. The helper has been source-reviewed but not executed against GitHub from the authoring environment.

## Reference

- [GitHub protected branches](https://docs.github.com/en/repositories/configuring-branches-and-merges-in-your-repository/managing-protected-branches/managing-a-branch-protection-rule)
- [GitHub Wiki editing](https://docs.github.com/en/communities/documenting-your-project-with-wikis/adding-or-editing-wiki-pages)
- [REST branch protection](https://docs.github.com/en/rest/branches/branch-protection)
