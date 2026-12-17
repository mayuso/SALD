# Prints the refactor's tracking metrics for the workspace this script lives in:
# - non-blank lines of the big game layers and of SALD/src (*.cpp, *.h)
# - SALD source files that call gl* directly, outside Platform/OpenGL
# - uniform names engine code sets as strings: SetInt/SetFloat/SetFloat3/SetMat4
#   calls whose name is a string literal or a buffer filled by snprintf
# plus the date and each repo's commit. Line comments (//) are ignored; block
# comments are not. Same output as metrics.sh.
#
# Usage: metrics.ps1

$Workspace = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path
$Src = Join-Path $Workspace 'SALD\src'

# Engine sources in a stable (ordinal) order
$EngineFiles = @(Get-ChildItem -Path $Src -Recurse -File -Include '*.cpp', '*.h' |
    Sort-Object { $_.FullName } -Culture ([System.Globalization.CultureInfo]::InvariantCulture))

function Get-NonBlankCount([string[]]$Paths) {
    $Total = 0
    foreach ($Path in $Paths) {
        $Total += @(Get-Content -LiteralPath $Path | Where-Object { $_ -match '\S' }).Count
    }
    return $Total
}

function Get-CommitOf([string]$Repo) {
    $RepoPath = Join-Path $Workspace $Repo
    $Hash = git -C $RepoPath rev-parse --short HEAD
    if (git -C $RepoPath status --porcelain) { return "$Hash + uncommitted changes" }
    return $Hash
}

$Setter = '\b(SetInt|SetFloat|SetFloat3|SetMat4)\s*\(\s*'

$GlFiles = 0
$LiteralNames = 0
$SnprintfNames = 0
foreach ($File in $EngineFiles) {
    # Lines with // comments removed
    $Code = @(Get-Content -LiteralPath $File.FullName | ForEach-Object { $_ -replace '//.*$', '' })
    $Rel = $File.FullName.Substring($Src.Length + 1)

    if (-not $Rel.StartsWith('Platform\OpenGL\') -and
        ($Code | Where-Object { $_ -cmatch '\bgl[A-Z][A-Za-z0-9_]*\s*\(' })) {
        $GlFiles++
    }

    $LiteralNames += @($Code | Where-Object { $_ -cmatch "$Setter`"" }).Count

    # Buffers written by snprintf in this file, then setter calls naming them
    $Buffers = @($Code | ForEach-Object {
            if ($_ -cmatch 'snprintf\s*\(\s*([A-Za-z_][A-Za-z0-9_]*)') { $Matches[1] }
        } | Sort-Object -Unique)
    if ($Buffers.Count -gt 0) {
        $Names = $Buffers -join '|'
        $SnprintfNames += @($Code | Where-Object { $_ -cmatch "$Setter($Names)\s*," }).Count
    }
}

$Layers = [ordered]@{
    'SALD-Sandbox3D/src/SandboxLayer.cpp' = 'SALD-Sandbox3D\src\SandboxLayer.cpp'
    'SALD-Sandbox3D/src/TownLayer.cpp'    = 'SALD-Sandbox3D\src\TownLayer.cpp'
    'SALD-Breakout/src/GameLayer.cpp'     = 'SALD-Breakout\src\GameLayer.cpp'
}

Write-Output "Date: $(Get-Date -Format 'yyyy-MM-dd')"
Write-Output "Commits: SALD $(Get-CommitOf 'SALD'), SALD-Breakout $(Get-CommitOf 'SALD-Breakout'), SALD-Sandbox3D $(Get-CommitOf 'SALD-Sandbox3D')"
Write-Output ''
Write-Output 'Non-blank lines'
foreach ($Name in $Layers.Keys) {
    Write-Output ('  {0,-36} {1,6}' -f $Name, (Get-NonBlankCount @(Join-Path $Workspace $Layers[$Name])))
}
Write-Output ('  {0,-36} {1,6}' -f "SALD/src ($($EngineFiles.Count) .cpp/.h files)", (Get-NonBlankCount $EngineFiles.FullName))
Write-Output ''
Write-Output "SALD files calling gl* outside Platform/OpenGL: $GlFiles"
Write-Output "String uniform names set by engine code:        $($LiteralNames + $SnprintfNames) ($LiteralNames literal, $SnprintfNames snprintf-built)"
