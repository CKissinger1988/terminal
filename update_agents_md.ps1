$root = "D:/"
$dirs = Get-ChildItem -Path $root -Directory
foreach ($dir in $dirs) {
    $path = Join-Path $dir.FullName "AGENTS.md"
    $msg = "integrated AI Coding Terminal (D:/terminal) is the main AI terminal for this project."
    if (!(Test-Path $path)) {
        $msg | Out-File $path -Encoding utf8
        Write-Host "Created $path"
    } else {
        Add-Content -Path $path -Value "`n$msg"
        Write-Host "Updated $path"
    }
}
