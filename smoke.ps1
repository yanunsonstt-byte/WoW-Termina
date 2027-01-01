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
Add-Type -AssemblyName System.Drawing
Add-Type @'
using System;
using System.Runtime.InteropServices;
public class TerminaPreview {
 [DllImport("user32.dll")] public static extern IntPtr GetDlgItem(IntPtr hwnd, int id);
 [DllImport("user32.dll",EntryPoint="SendMessageW",CharSet=CharSet.Unicode)] public static extern IntPtr ReadText(IntPtr h,uint m,IntPtr w,System.Text.StringBuilder s);
 [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr h, IntPtr dc, uint flags);
 [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr h, out RECT rect);
 [DllImport("user32.dll")] public static extern IntPtr SendMessage(IntPtr h, uint m, IntPtr w, IntPtr l);
 [StructLayout(LayoutKind.Sequential)] public struct RECT {public int Left, Top, Right, Bottom;}
}
'@
function Save-Preview($hwnd,$file) {
  $rect=New-Object TerminaPreview+RECT
  if (![TerminaPreview]::GetWindowRect($hwnd,[ref]$rect)){return}
  $im=New-Object Drawing.Bitmap ($rect.Right-$rect.Left),($rect.Bottom-$rect.Top)
  $g=[Drawing.Graphics]::FromImage($im)
  $dc=$g.GetHdc()
  $ok=[TerminaPreview]::PrintWindow($hwnd,$dc,2)
  $g.ReleaseHdc($dc)
  if ($ok){ $im.Save((Join-Path $pwd $file),[Drawing.Imaging.ImageFormat]::Png) }
  $g.Dispose(); $im.Dispose()
}

function Assert-TerminaWindow {
  for ($i=0; $i -lt 60; $i++) {
    $term=Get-Process -Name 'WoW-Termina' -ErrorAction SilentlyContinue | Where-Object { $_.Path -eq $exe -and $_.MainWindowTitle -like "*$ver*" }
    if ($term) {
      Write-Host "Windows UI launched $($term.MainWindowTitle)"
      Start-Sleep -Milliseconds 350
      $term.Refresh()
      $hwnd=$term.MainWindowHandle
      Save-Preview $hwnd 'guides.png'
      [void][TerminaPreview]::SendMessage($hwnd,273,61,0)
      [void][TerminaPreview]::SendMessage($hwnd,273,66,0)
      Save-Preview $hwnd 'chat.png'
      [void][TerminaPreview]::SendMessage($hwnd,273,78,0)
      [void][TerminaPreview]::SendMessage($hwnd,273,81,0)
      Save-Preview $hwnd 'beginner.png'
      [void][TerminaPreview]::SendMessage($hwnd,273,87,0)
      $draft=[TerminaPreview]::GetDlgItem($hwnd,23)
      $copy=New-Object Text.StringBuilder 500
      [void][TerminaPreview]::ReadText($draft,13,500,$copy)
      if($copy.ToString() -notlike '*primeira masmorra*'){throw 'Missing dungeon draft'}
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
function Open-Wizard {
  $script:launcher=Start-Process $installer -PassThru
  for($i=0;$i -lt 75;$i++){
    $p=Get-Process -Name TerminaWizard -ErrorAction SilentlyContinue | Where-Object { $_.MainWindowTitle -like "*$ver*" } | Select-Object -First 1
    if($p){$script:wh=$p.MainWindowHandle;Start-Sleep -Milliseconds 250;return}
    if($launcher.HasExited){throw "Wizard quit prematurely $($launcher.ExitCode)"}
    Start-Sleep -Milliseconds 200
  }
  throw 'Missing native wizard'
}
function Press-Wizard([int]$id) {
  [void][TerminaPreview]::SendMessage($wh,273,$id,0)
  Start-Sleep -Milliseconds 125
}
function Wait-Button([string]$expected) {
  $b=[TerminaPreview]::GetDlgItem($wh,1)
  $sb=New-Object Text.StringBuilder 160
  for($i=0;$i -lt 120;$i++){
    [void][TerminaPreview]::ReadText($b,13,160,$sb)
    if($sb.ToString() -eq $expected){return}
    Start-Sleep -Milliseconds 150
  }
  Save-Preview $wh 'error.png'
  throw "Expected $expected, got $sb"
}
function Close-Wizard([int]$rc){
  Press-Wizard 2
  if(!$launcher.WaitForExit(10000) -or $launcher.ExitCode -ne $rc){throw "Wizard exit $($launcher.ExitCode) expected $rc"}
}
Open-Wizard
Wait-Button 'Instalar Termina'
Save-Preview $wh 'setup.png'
Press-Wizard 3
Wait-Button 'Install Termina'
Press-Wizard 3
Wait-Button 'Instalar Termina'
Press-Wizard 3
Press-Wizard 7
Save-Preview $wh 'no-addon.png'
Press-Wizard 7
Press-Wizard 1
Wait-Button 'Abrir Termina'
Save-Preview $wh 'done.png'
Close-Wizard 0
if (!(Test-Path "$addons\WoWTermina\WoWTermina.toc")){throw 'Game addon copy failed'}
# A conflicting destination must not be overwritten.
New-Item -ItemType Directory -Path "$addons\.Termina-previous" -Force | Out-Null
Set-Content "$addons\.Termina-previous\keep.txt" 'keep'
Open-Wizard
Wait-Button 'Atualizar Termina'
Press-Wizard 1
Wait-Button 'Abrir Termina'
Save-Preview $wh 'partial.png'
Close-Wizard 4
if((Get-Content "$addons\.Termina-previous\keep.txt") -ne 'keep'){throw 'Backup modified'}
Remove-Item "$addons\.Termina-previous\keep.txt"
Remove-Item "$addons\.Termina-previous"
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
