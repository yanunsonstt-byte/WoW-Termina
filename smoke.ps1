$ErrorActionPreference = 'Stop'
$probe=Start-Process -FilePath (Resolve-Path "journal-probe.exe").Path -PassThru -Wait
if ($probe.ExitCode -ne 0) {throw "DPAPI and SQLite check failed $($probe.ExitCode)"}
Write-Host "Real Windows DPAPI and SQLite round trip OK"
$ver = (Get-Content VERSION -Raw).Trim()
$root = Join-Path $env:LOCALAPPDATA 'Programs\WoW Termina'
$exe = Join-Path $root 'app\WoW-Termina.exe'
$installer = (Resolve-Path "WoW-Termina-Setup-$ver.exe").Path
if (Test-Path $root) {throw 'Expected a fresh CI profile'}
function Invoke-TerminaSetup([string]$options) {
  $p=Start-Process -FilePath $installer -ArgumentList $options -PassThru
  if (!$p.WaitForExit(50000) -or $p.ExitCode -ne 0) {throw "Installer failed $($p.ExitCode)"}
}
function Assert-TerminaWindow {
  for ($i=0; $i -lt 60; $i++) {
    $term=Get-Process -Name 'WoW-Termina' -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe -and $_.MainWindowTitle -like "*$ver*" }
    if ($term) {
      Write-Host "Windows UI launched $($term.MainWindowTitle)"
      $term.CloseMainWindow() | Out-Null
      if (!$term.WaitForExit(10000)){throw 'Application did not close'}
      return
    }
    Start-Sleep -Milliseconds 250
  }
  throw 'No Termina window'
}
$game=Join-Path $env:RUNNER_TEMP 'WoW Test Client'
$addons=Join-Path $game 'Interface\AddOns'
New-Item -ItemType Directory -Path $addons -Force | Out-Null
New-Item -ItemType File -Path "$game\Wow.exe" | Out-Null
New-Item 'HKCU:\Software\WoWTermina' -Force | Out-Null
Set-ItemProperty 'HKCU:\Software\WoWTermina' GamePath $game
Invoke-TerminaSetup '/S'
if (!(Test-Path "$addons\WoWTermina\WoWTermina.toc")){throw 'Game addon copy failed'}
Set-Content "$addons\WoWTermina\WoWTermina.lua" -Value 'old'
$expected=(Get-FileHash "WoW-Termina-$ver.exe").Hash
if ((Get-FileHash $exe).Hash -ne $expected) {throw 'Wrong installed file'}
$shell=New-Object -ComObject WScript.Shell
foreach ($folder in 'Desktop','Programs'){
  $link=Join-Path ($shell.SpecialFolders.Item($folder)) 'WoW Termina.lnk'
  if (!(Test-Path $link) -or $shell.CreateShortcut($link).TargetPath -ne $exe) {throw "Invalid shortcut $link"}
}
if (!(Test-Path "$root\app\WoWTermina\WoWTermina.toc")) {throw 'Missing addon'}
Start-Process $exe
Assert-TerminaWindow
Invoke-TerminaSetup '/S /UPDATE'
if ((Get-FileHash "$addons\WoWTermina\WoWTermina.lua").Hash -ne (Get-FileHash "$root\app\WoWTermina\WoWTermina.lua").Hash){throw 'Addon update failed'}
Assert-TerminaWindow
if ((Get-FileHash "$root\previous\WoW-Termina.exe").Hash -ne $expected) {throw 'Missing recovery copy'}
if ((Get-FileHash $exe).Hash -ne $expected) {throw 'Installer mismatch'}
Start-Process "$root\Uninstall.exe" -ArgumentList '/S' -Wait
if (Test-Path $exe) {throw 'Uninstall failed'}
Write-Host 'Windows installation, launch, shortcuts, update, backup, restart and removal OK'
