Unicode true
!include "MUI2.nsh"
!include "FileFunc.nsh"
!include "x64.nsh"
!include "LogicLib.nsh"
!define APP "WoW Termina"
!define KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\WoWTermina"
Name "WoW Termina ${VER} Beta"
OutFile "dist/WoW-Termina-Setup-${VER}.exe"
InstallDir "$LOCALAPPDATA\Programs\WoW Termina"
RequestExecutionLevel user
SetCompressor /SOLID lzma
Icon "app.ico"
VIProductVersion "${VER}.0"
VIAddVersionKey "ProductName" "WoW Termina"
VIAddVersionKey "FileDescription" "WoW Termina Setup"
VIAddVersionKey "FileVersion" "${VER}"
VIAddVersionKey "LegalCopyright" "WoW Termina contributors"
Var Updating
Var HadOld
Var Result
Var FromWizard
Var WizardWindow
!define MUI_BGCOLOR "151622"
!define MUI_TEXTCOLOR "F4F0E9"
; Interactive installs run the native wizard. The existing silent path is also
; used by the updater and never depends on the wizard or on UI automation.
Page instfiles
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "PortugueseBR"
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Spanish"
!include "addon.nsh"

!macro CleanPayload dir
 Delete "$INSTDIR\${dir}\WoW-Termina.exe"
 Delete "$INSTDIR\${dir}\README.txt"
 Delete "$INSTDIR\${dir}\LICENSE.txt"
 Delete "$INSTDIR\${dir}\WoWTermina\WoWTermina.toc"
 Delete "$INSTDIR\${dir}\WoWTermina\WoWTermina.lua"
 Delete "$INSTDIR\${dir}\WoWTermina\Clock.tga"
 RMDir "$INSTDIR\${dir}\WoWTermina"
 RMDir "$INSTDIR\${dir}"
!macroend

!macro WaitForClose
 StrCpy $1 80
 waitloop:
 System::Call 'kernel32::OpenMutexW(i 0x100000,i 0,w "Local\WoWTermina040")p.r0'
 StrCmp $0 0 idle
 System::Call 'kernel32::CloseHandle(p r0)'
 Sleep 150
 IntOp $1 $1 - 1
 IntCmp $1 0 blocked blocked waitloop
 blocked:
 MessageBox MB_OK|MB_ICONEXCLAMATION "Feche o WoW Termina. / Close WoW Termina. / Cierra WoW Termina." /SD IDOK
 SetErrorLevel 2
 Abort
 idle:
!macroend
!macro Status phase
 StrCmp $FromWizard 1 0 +2
 SendMessage $WizardWindow 0x8077 ${phase} 0 /TIMEOUT=500
!macroend
Function .onInit
 ${IfNot} ${RunningX64}
   MessageBox MB_OK "Windows x64 required." /SD IDOK
   Abort
 ${EndIf}
 StrCpy $INSTDIR "$LOCALAPPDATA\Programs\WoW Termina"
 StrCpy $Updating 0
 ${GetParameters} $0
 ClearErrors
 ${GetOptions} $0 "/UPDATE" $1
 IfErrors +2
 StrCpy $Updating 1
 StrCpy $FromWizard 0
 Call DetectClient
 IfSilent background
 SetSilent silent
 InitPluginsDir
 SetOutPath "$PLUGINSDIR"
 File "/oname=TerminaWizard.exe" "TerminaWizard.exe"
 System::Call 'kernel32::SetEnvironmentVariableW(w "TERMINA_PACKAGE", w "$EXEPATH")'
 System::Call 'kernel32::SetEnvironmentVariableW(w "TERMINA_CLIENT", w "$Game")'
 System::Call 'kernel32::SetEnvironmentVariableW(w "TERMINA_ROOT", w "$INSTDIR")'
 ReadRegStr $0 HKCU "Software\WoWTermina" "Language"
 System::Call 'kernel32::SetEnvironmentVariableW(w "TERMINA_LANG", w r0)'
 ClearErrors
 ExecWait '"$PLUGINSDIR\TerminaWizard.exe"' $0
 IfErrors launchError
 SetErrorLevel $0
 Quit
 launchError:
 MessageBox MB_OK|MB_ICONSTOP "WoW Termina · Não foi possível abrir o instalador. / Cannot start setup. / No se pudo iniciar."
 SetErrorLevel 3
 Quit
 background:
 ${GetParameters} $0
 ClearErrors
 ${GetOptions} $0 "/TERMUI" $1
 IfErrors normal
 StrCpy $FromWizard 1
 FindWindow $WizardWindow "WoWTerminaWizard112"
 ReadEnvStr $Game "TERMINA_CLIENT"
 ReadEnvStr $InstallAddon "TERMINA_ADDON"
 StrCmp $InstallAddon 0 normal
 StrCmp $InstallAddon 1 0 invalidGame
 Call ValidateClient
 StrCmp $0 1 normal
 invalidGame:
 SetErrorLevel 6
 Quit
 normal:
FunctionEnd

Section "WoW Termina"
 SetShellVarContext current
 !insertmacro Status 1
 !insertmacro WaitForClose
 !insertmacro Status 2
 StrCpy $HadOld 0
 SetOutPath "$INSTDIR"
 !insertmacro CleanPayload "stage"
 ClearErrors
 SetOutPath "$INSTDIR\stage"
 File "/oname=WoW-Termina.exe" "WoW-Termina.exe"
 File "/oname=README.txt" "README.md"
 File "LICENSE.txt"
 SetOutPath "$INSTDIR\stage\WoWTermina"
 File "WoWTermina/WoWTermina.toc"
 File "WoWTermina/WoWTermina.lua"
 File "WoWTermina/Clock.tga"
 SetOutPath "$INSTDIR"
 IfErrors failed
 IfFileExists "$INSTDIR\app\WoW-Termina.exe" 0 activate
 !insertmacro CleanPayload "previous"
 ClearErrors
 Rename "$INSTDIR\app" "$INSTDIR\previous"
 IfErrors failed
 StrCpy $HadOld 1
 activate:
 !insertmacro Status 3
 ClearErrors
 Rename "$INSTDIR\stage" "$INSTDIR\app"
 IfErrors restore
 SetOutPath "$INSTDIR\app"
 WriteUninstaller "$INSTDIR\Uninstall.exe"
 CreateShortCut "$DESKTOP\WoW Termina.lnk" "$INSTDIR\app\WoW-Termina.exe"
 CreateShortCut "$SMPROGRAMS\WoW Termina.lnk" "$INSTDIR\app\WoW-Termina.exe"
 WriteRegStr HKCU "${KEY}" "DisplayName" "WoW Termina Beta"
 WriteRegStr HKCU "${KEY}" "DisplayVersion" "${VER}"
 WriteRegStr HKCU "${KEY}" "InstallLocation" "$INSTDIR"
 WriteRegStr HKCU "${KEY}" "DisplayIcon" "$INSTDIR\app\WoW-Termina.exe"
 WriteRegStr HKCU "${KEY}" "UninstallString" '"$INSTDIR\Uninstall.exe"'
 IfErrors rollback
 !insertmacro Status 4
 Call CopyAddon
 !insertmacro Status 5
 StrCmp $FromWizard 1 0 +3
 StrCmp $Result "$(FailedAddon)" 0 +2
 SetErrorLevel 4
 StrCmp $Updating 1 0 done
 ClearErrors
 Exec '"$INSTDIR\app\WoW-Termina.exe"'
 IfErrors rollback
 Goto done
 rollback:
 SetOutPath "$INSTDIR"
 !insertmacro CleanPayload "app"
 restore:
 StrCmp $HadOld 1 0 failed
 ClearErrors
 Rename "$INSTDIR\previous" "$INSTDIR\app"
 IfErrors failed
 StrCmp $Updating 1 0 failed
 Exec '"$INSTDIR\app\WoW-Termina.exe"'
 failed:
 SetErrorLevel 3
 MessageBox MB_OK|MB_ICONSTOP "Falha ao instalar. / Installation failed. / Error de instalación." /SD IDOK
 Abort
 done:
SectionEnd

Section "Uninstall"
 SetShellVarContext current
 !insertmacro WaitForClose
 Delete "$DESKTOP\WoW Termina.lnk"
 Delete "$SMPROGRAMS\WoW Termina.lnk"
 !insertmacro CleanPayload "app"
 !insertmacro CleanPayload "previous"
 !insertmacro CleanPayload "stage"
 DeleteRegKey HKCU "${KEY}"
 Delete "$INSTDIR\Uninstall.exe"
 RMDir "$INSTDIR"
SectionEnd
