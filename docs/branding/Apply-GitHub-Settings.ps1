[CmdletBinding()]
param(
    [switch]$ProtectMain,
    [switch]$PublishWiki,
    [switch]$Apply,
    [switch]$ReplaceWikiPages,
    [switch]$RequireIndependentReview
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
if (-not ($ProtectMain -or $PublishWiki)) {
    throw 'Choose -ProtectMain and/or -PublishWiki. Omit -Apply to preview.'
}

function Invoke-Native {
    param([string]$Program, [string[]]$Arguments)
    $output = & $Program @Arguments
    if ($LASTEXITCODE -ne 0) {
        throw "$Program failed (exit $LASTEXITCODE). No failure is ignored."
    }
    return $output
}

$engine = 'YoungJibbit95/Novacore-Engine'
$game = 'YoungJibbit95/Nemisis'
$contexts = @{
    $engine = @('Ubuntu Clang', 'Windows MSVC', 'Jolt Ubuntu Clang', 'Jolt Windows MSVC')
    $game = @('Ubuntu Clang', 'Windows MSVC', 'Jolt / Ubuntu Clang', 'Jolt / Windows MSVC', 'Native UI / Ubuntu Clang', 'Native UI / Windows MSVC')
}

if ($ProtectMain) {
    Get-Command gh -ErrorAction Stop | Out-Null
    $reviewCount = if ($RequireIndependentReview) { 1 } else { 0 }
    # A path-filtered editor smoke is deliberately not a universal required
    # check: unrelated PRs would otherwise wait for a job that does not run.
    # Review settings and exact current check names before using -Apply.
    foreach ($repo in @($engine, $game)) {
        $repoInfo = (Invoke-Native gh @('api', "repos/$repo") | Out-String | ConvertFrom-Json)
        if (-not $repoInfo.permissions.admin -or $repoInfo.default_branch -ne 'main') {
            throw "Missing admin permission or unexpected default branch in $repo."
        }
        $protected = (Invoke-Native gh @('api', "repos/$repo/branches/main", '--jq', '.protected') | Out-String).Trim()
        $rulesets = (Invoke-Native gh @('api', "repos/$repo/rulesets", '--jq', 'length') | Out-String).Trim()
        if ($protected -ne 'false' -or $rulesets -ne '0') {
            Write-Warning "Existing protection or ruleset detected for $repo. Review in GitHub; not replacing."
            continue
        }

        $body = @{
            required_status_checks = @{ strict = $false; contexts = @($contexts[$repo]) }
            enforce_admins = $true
            required_pull_request_reviews = @{
                required_approving_review_count = $reviewCount
                dismiss_stale_reviews = $true
                require_code_owner_reviews = $false
                require_last_push_approval = $false
            }
            restrictions = $null
            required_conversation_resolution = $true
            allow_force_pushes = $false
            allow_deletions = $false
            required_linear_history = $false
            lock_branch = $false
        } | ConvertTo-Json -Depth 8
        Write-Host "Proposed main protection: $repo"
        Write-Output $body
        if ($Apply) {
            $temp = [IO.Path]::GetTempFileName()
            try {
                [IO.File]::WriteAllText($temp, $body, [Text.UTF8Encoding]::new($false))
                Invoke-Native gh @('api', '--method', 'PUT', "repos/$repo/branches/main/protection", '--input', $temp) | Out-Null
                $actual = (Invoke-Native gh @('api', "repos/$repo/branches/main", '--jq', '.protected') | Out-String).Trim()
                if ($actual -ne 'true') { throw "Could not verify protection for $repo." }
                Write-Host "Verified protected: $repo/main"
            } finally {
                Remove-Item -LiteralPath $temp -Force
            }
        }
    }
}

if ($PublishWiki) {
    Get-Command git -ErrorAction Stop | Out-Null
    $source = (Resolve-Path (Join-Path $PSScriptRoot '../wiki')).Path
    $repository = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
    $pages = @('Home.md','Getting-Started.md','Architecture.md','World-Editor.md','Rendering.md','Physics.md','Runtime-and-ECS.md','Animation-and-Assets.md','Networking.md','Dedicated-Server.md','Validation.md','_Sidebar.md','_Footer.md')
    $dirty = (Invoke-Native git @('-C', $repository, 'status', '--porcelain', '--', 'docs/wiki', 'docs/branding') | Out-String).Trim()
    if ($dirty) { throw 'Wiki or branding source has local edits. Review and commit first.' }
    $revision = (Invoke-Native git @('-C', $repository, 'rev-parse', 'HEAD') | Out-String).Trim()
    Write-Host "Source revision: $revision. Publish only after the visual source has been merged to main."
    # GitHub requires an initial Wiki page before its separate Git repository
    # can be cloned. Use the web Wiki tab to initialize it if necessary.
    $checkout = Join-Path ([IO.Path]::GetTempPath()) ("NovaCore-wiki-" + [Guid]::NewGuid().ToString('N'))
    Invoke-Native git @('clone', "https://github.com/$engine.wiki.git", $checkout) | Out-Null
    foreach ($page in $pages) {
        $inputPath = Join-Path $source $page
        if (-not (Test-Path -LiteralPath $inputPath -PathType Leaf)) {
            throw "Missing managed page $page."
        }
        $content = [IO.File]::ReadAllText($inputPath)
        # Use absolute native Wiki links rather than repository Markdown paths.
        $content = $content -replace '\]\(\./([A-Za-z0-9_-]+)\.md\)', ('](https://github.com/' + $engine + '/wiki/$1)')
        $content = $content -replace 'src="\.\./branding/', 'src="https://raw.githubusercontent.com/YoungJibbit95/Novacore-Engine/main/docs/branding/'
        $target = Join-Path $checkout $page
        if ((Test-Path -LiteralPath $target) -and ([IO.File]::ReadAllText($target) -ne $content) -and -not $ReplaceWikiPages) {
            throw "Existing page $page differs. Review $checkout and rerun with -ReplaceWikiPages only if intentional."
        }
        [IO.File]::WriteAllText($target, $content, [Text.UTF8Encoding]::new($false))
    }
    Invoke-Native git (@('-C', $checkout, 'add', '--') + $pages) | Out-Null
    Invoke-Native git @('-C', $checkout, 'diff', '--cached', '--stat') | Write-Output
    Write-Host "Review checkout: $checkout"
    if ($Apply) {
        $changes = (Invoke-Native git @('-C', $checkout, 'diff', '--cached', '--name-only') | Out-String).Trim()
        if ($changes) {
            Invoke-Native git @('-C', $checkout, 'commit', '-m', "Publish NovaCore handbook from $revision") | Write-Output
            # Non-force push to the cloned wiki default branch only.
            Invoke-Native git @('-C', $checkout, 'push') | Write-Output
            Write-Host "Published: https://github.com/$engine/wiki"
        } else { Write-Host 'Wiki pages are already unchanged.' }
    } else {
        Write-Host 'Preview only: no Wiki commit or push. Inspect git diff --cached in the checkout.'
    }
}
