# Handbook source and GitHub Wiki publication

The [handbook](./Home.md) is the versioned source for a GitHub Wiki, including the native `_Sidebar.md` and `_Footer.md` files. It works immediately as repository documentation. Native Wiki publication is a separate Git operation; there is no CI or Pages deployment.

## Native GitHub Wiki

The source pages include custom SVG illustrations served from the engine repository, a sidebar and footer. Merging them into the code repository does **not** publish the native Wiki. The separate default branch of the wiki Git repository must receive the pages. See the [GitHub Wiki tab](https://github.com/YoungJibbit95/Novacore-Engine/wiki) and the steps below; no CI changes are required.

## Maintainer helper

See [Repository administration](../branding/Repository-Settings.md) for a local preview/publish script that uses the real Wiki Git repository and an optional branch protection setup. It is deliberately not a CI workflow.

## Publish manually (repository maintainer)

1. Verify the handbook PR is merged. Open the [Wiki tab](https://github.com/YoungJibbit95/Novacore-Engine/wiki); if it has never been initialized, use **Create the first page**. Preserve any existing pages. Only users with Wiki write access can publish.
2. From a clean local checkout of NovaCore main, run the PowerShell commands below. They clone the separate wiki Git repository, copy only the managed pages, and convert local Markdown links to GitHub Wiki page links. They do not delete pages or push anything.
3. Review the resulting diff, including any existing page changes. Commit and push only after review, then open the Wiki tab and check navigation and the sidebar.

```powershell
# Run from the repository root; use a new, non-existing sibling directory.
$source = (Resolve-Path 'docs/wiki').Path
$target = Join-Path (Split-Path (Get-Location).Path -Parent) 'Novacore-Engine.wiki'
if (Test-Path $target) { throw 'Choose a fresh wiki checkout directory.' }
git clone https://github.com/YoungJibbit95/Novacore-Engine.wiki.git $target
if ($LASTEXITCODE -ne 0) { throw 'Wiki clone failed; verify access and initialization.' }
$pages = @(
    'Home.md',
    'Getting-Started.md',
    'Architecture.md',
    'World-Editor.md',
    'Rendering.md',
    'Physics.md',
    'Runtime-and-ECS.md',
    'Animation-and-Assets.md',
    'Networking.md',
    'Dedicated-Server.md',
    'Validation.md',
    '_Sidebar.md', '_Footer.md'
)
foreach ($page in $pages) {
    $content = Get-Content -Raw -Encoding UTF8 (Join-Path $source $page)
    $content = $content -replace '\]\(\./([A-Za-z0-9_-]+)\.md\)', '](https://github.com/YoungJibbit95/Novacore-Engine/wiki/$1)'
    $content = $content -replace 'src="\.\./branding/', 'src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/'
    [System.IO.File]::WriteAllText((Join-Path $target $page), $content, [System.Text.UTF8Encoding]::new($false))
}
git -C $target status --short
git -C $target diff
# Review changed and newly added pages before proceeding.
# git -C $target add -- $pages
# git -C $target commit -m "Publish NovaCore engine handbook"
# git -C $target push
```

The commented publication commands are intentionally not automatic. If the native Wiki already contains substantive content, review and reconcile it rather than replacing it blindly.

## Maintain the handbook

Edit the versioned source in this directory, verify links and actual API contracts, and publish reviewed changes to the Wiki separately. Do not treat wiki pages as a competing roadmap or duplicate implementation specifications. Never add secrets, local machine paths or unreviewed external art. Keep speculative features labeled as targets and point to the existing technical source.
