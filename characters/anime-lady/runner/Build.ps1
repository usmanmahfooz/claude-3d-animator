$ErrorActionPreference = "Stop"
Push-Location (Join-Path $PSScriptRoot 'Source')
try {
    foreach ($pair in @("main animate","track track","model_sheet sheet","check check","check_flow check_flow","check_views check_views")) {
        $source, $target = $pair.Split(" ")
        & g++ -std=c++17 -O2 -Wall -static "$source.cpp" -o "$target.exe"
        if ($LASTEXITCODE -ne 0) { throw "Build failed in $source.cpp" }
        if ($target.StartsWith("check")) {
            & ".\$target.exe"
            if ($LASTEXITCODE -ne 0) { throw "Test failed in $target" }
        }
    }
} finally { Pop-Location }
