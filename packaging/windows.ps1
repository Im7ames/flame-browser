param(
    [Parameter(Mandatory)][string] $Archive,
    [Parameter(Mandatory)][string] $Version
)
$ErrorActionPreference = 'Stop'
$workspace = (Get-Location).Path
$staging = Join-Path $env:RUNNER_TEMP 'flame-installer'
Expand-Archive -LiteralPath $Archive -DestinationPath $staging
$payload = Join-Path $staging 'servo'
if (!(Test-Path -LiteralPath (Join-Path $payload 'servoshell.exe'))) {
    throw 'Windows archive did not contain servoshell.exe'
}
Rename-Item -LiteralPath (Join-Path $payload 'servoshell.exe') -NewName 'Flame.exe'
$iscc = Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 6/ISCC.exe'
& $iscc "/O$workspace" "/DReleaseVersion=$($Version.TrimStart('v'))" "/DPayload=$payload" packaging/flame.iss
if ($LASTEXITCODE -ne 0) { throw "Installer compilation failed with exit code $LASTEXITCODE" }
$installer = Join-Path $workspace 'Flame.exe'
$testInstall = Join-Path $env:RUNNER_TEMP 'flame-test-install'
$result = Start-Process -FilePath $installer -ArgumentList '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART', '/NOICONS', "/DIR=`"$testInstall`"" -Wait -PassThru -WindowStyle Hidden
if ($result.ExitCode -ne 0 -or !(Test-Path -LiteralPath (Join-Path $testInstall 'Flame.exe'))) {
    throw 'Silent installation smoke test failed'
}
