param([int]$Fps=60, [int]$Width=1080, [int]$Jobs=5)
$ErrorActionPreference = "Stop"
if ($Fps -lt 1 -or $Fps -gt 120 -or $Width -lt 18 -or $Width % 18 -ne 0 -or $Jobs -lt 1) {
    throw "Choose 1 to 120 fps, a positive width divisible by 18 and at least one worker."
}
Push-Location $PSScriptRoot
try {
    $output = New-Item -ItemType Directory -Path ("Renders-" + (Get-Date -Format "yyyyMMdd-HHmmss"))
    foreach ($view in "front","rear","left","right") {
        & python -B Source/render.py "run$view" (Join-Path $output.FullName "$view.mov") --width $Width --fps $Fps --jobs $Jobs
        if ($LASTEXITCODE -ne 0) { throw "Could not render $view" }
    }
    & python -B Source/render.py views (Join-Path $output.FullName "All-angles.mp4") --width ($Width*16/9) --fps $Fps --jobs $Jobs
    if ($LASTEXITCODE -ne 0) { throw "Could not render the preview" }
    Write-Output $output.FullName
} finally { Pop-Location }
