# Builds SALD on its own, then SALD-Breakout and SALD-Sandbox3D against the
# workspace's SALD checkout (SALD_SOURCE_DIR=<workspace>/SALD), not their
# vendor/sald submodules. Each repo builds into <workspace>/build/<repo>, with
# its build log and a per-target warning count.
#
# Usage: build_all.ps1 [--release]    (Debug by default)

$Config = 'Debug'
foreach ($Arg in $args) {
    switch -Regex ($Arg) {
        '^-{1,2}release$' { $Config = 'Release' }
        '^-{1,2}debug$' { $Config = 'Debug' }
        '^(-h|-{1,2}help)$' { Get-Content $PSCommandPath -TotalCount 6; exit 0 }
        default { Write-Error "Unknown option: $Arg (use --release or --debug)"; exit 2 }
    }
}

$Workspace = (Resolve-Path (Join-Path $PSScriptRoot '..\..')).Path -replace '\\', '/'
$SaldDir = "$Workspace/SALD"

# Unique compiler/linker/MSBuild warnings in a log, counted per target.
# MSBuild repeats each warning in its end-of-build summary, hence -Unique.
function Get-WarningSummary([string]$Log) {
    $Warnings = Get-Content $Log |
        Where-Object { $_ -match ': warning [A-Z]+[0-9]+:|: warning:' } |
        ForEach-Object { $_ -replace '^\s*(\d+>)?', '' } |
        Sort-Object -Unique
    $Lines = @("    warnings: $(@($Warnings).Count)")
    $Warnings |
        Group-Object { if ($_ -match '[\\/]?([^\\/\[\]]+)\.vcxproj\]\s*$') { $Matches[1] } else { '(no target)' } } |
        ForEach-Object { $Lines += ('      {0,-28} {1}' -f $_.Name, $_.Count) }
    return $Lines
}

function Build-Repo([string]$Repo, [string[]]$ExtraArgs = @()) {
    $Src = "$Workspace/$Repo"
    $Bin = "$Workspace/build/$Repo"
    $Log = "$Bin/build-$Config.log"

    Write-Host "==> $Repo ($Config)"
    # Out-Host: keep cmake's output out of this function's return value
    & cmake -S $Src -B $Bin "-DCMAKE_BUILD_TYPE=$Config" @ExtraArgs | Out-Host
    if ($LASTEXITCODE -ne 0) { Write-Error "$Repo configure failed"; exit 1 }

    & cmake --build $Bin --config $Config --parallel | Tee-Object -Variable Output | Out-Host
    $BuildExit = $LASTEXITCODE
    $Output | Out-File -FilePath $Log -Encoding utf8
    if ($BuildExit -ne 0) { Write-Error "$Repo build failed (log: $Log)"; exit 1 }

    return @("  $Repo") + (Get-WarningSummary $Log)
}

$Summary = @()
$Summary += Build-Repo 'SALD'
$Summary += Build-Repo 'SALD-Breakout' @("-DSALD_SOURCE_DIR=$SaldDir")
$Summary += Build-Repo 'SALD-Sandbox3D' @("-DSALD_SOURCE_DIR=$SaldDir")

Write-Host ''
Write-Host "==> Build summary ($Config)"
$Summary | ForEach-Object { Write-Host $_ }
exit 0
