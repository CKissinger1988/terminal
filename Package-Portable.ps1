# Package-Portable.ps1
# Collects build artifacts into the release folder for a standalone distribution.

$sourceBase = "D:/terminal/artifacts/bin/CascadiaPackage_x64_Release" # Adjust based on build config
$dest = "D:/terminal/release"

if (!(Test-Path $sourceBase)) {
    Write-Error "Build output not found at $sourceBase. Please build the CascadiaPackage project in Visual Studio first."
    exit
}

Write-Host "Collecting files from $sourceBase to $dest..."

# Copy all files from the package output
Copy-Item -Path "$sourceBase/*" -Destination $dest -Recurse -Force

# Ensure .portable marker exists
if (!(Test-Path "$dest/.portable")) {
    "" | Out-File "$dest/.portable"
}

Write-Host "Portable distribution prepared in $dest"
Write-Host "You can now share the $dest folder."
