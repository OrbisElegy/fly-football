$projectRoot = Split-Path -Parent $PSScriptRoot
$localCompiler = Join-Path $projectRoot '.tools/w64devkit/bin'
if (Test-Path (Join-Path $localCompiler 'g++.exe')) {
    $env:PATH = "$localCompiler;$env:PATH"
}
$env:TMP = (New-Item -ItemType Directory -Force (Join-Path $PSScriptRoot 'attack_tmp')).FullName
$env:TEMP = $env:TMP
Set-Location -LiteralPath $projectRoot
g++ -pipe -Ikit -std=c++17 -O2 v2/lab.cpp -o v2/attack_lab.exe
if ($LASTEXITCODE -ne 0) { exit 1 }
g++ -pipe -Ikit -std=c++17 -O2 -DATTACK_TUNING v2/lab.cpp -o v2/attack_labt.exe
exit $LASTEXITCODE
