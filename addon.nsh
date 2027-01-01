!include "nsDialogs.nsh"
Var Game
Var PathEdit
Var Opt
Var InstallAddon
Var Destination
Var Backup
Var AddonUI
!macro say token pt en es
 LangString ${token} ${LANG_PORTUGUESEBR} "${pt}"
 LangString ${token} ${LANG_ENGLISH} "${en}"
 LangString ${token} ${LANG_SPANISH} "${es}"
!macroend
!macro AddonLanguages
 !insertmacro say Pick "Instalar o addon do WoW Termina" "Install the WoW Termina addon" "Instalar el addon de WoW Termina"
 !insertmacro say Where "Selecione a pasta do cliente Forever que contém Interface." "Select the Forever client folder containing Interface." "Elige la carpeta del cliente Forever que contiene Interface."
 !insertmacro say Browse "Procurar pasta" "Browse" "Elegir carpeta"
 !insertmacro say Bad "Cliente inválido. Escolha a pasta do jogo ou desmarque o addon." "Invalid client. Select the game folder or uncheck the addon." "Cliente no válido. Selecciona el juego o desmarca el addon."
 !insertmacro say Ready "Addon instalado. Abra o jogo e use /termina." "Addon installed. Open the game and type /termina." "Addon instalado. Abre el juego y usa /termina."
 !insertmacro say SkipAddon "Addon opcional disponível na pasta do Termina." "Optional addon available in the Termina folder." "Addon opcional en la carpeta de Termina."
 !insertmacro say FailedAddon "O aplicativo foi instalado, mas o addon falhou. Feche o jogo e tente de novo ou execute o instalador para mudar a pasta." "App installed. Addon failed. Close the game and retry or run Setup to change folder." "Aplicación instalada. Falló el addon. Cierra el juego y reintenta o ejecuta el instalador para cambiar la carpeta."
!macroend
!insertmacro AddonLanguages
Function ValidateClient
 StrCpy $0 0
 IfFileExists "$Game\Interface\AddOns\*.*" 0 checkData
 Goto executable
 checkData:
 IfFileExists "$Game\Data\*.*" 0 invalid
 executable:
 IfFileExists "$Game\Wow.exe" valid
 IfFileExists "$Game\WoWForever.exe" valid
 IfFileExists "$Game\Wow-64.exe" valid invalid
 valid:
 StrCpy $0 1
 invalid:
FunctionEnd
!macro TryClient path
 StrCpy $Game "${path}"
 Call ValidateClient
 StrCmp $0 1 found
!macroend
Function DetectClient
 StrCpy $InstallAddon 0
 StrCpy $Result "$(SkipAddon)"
 ReadRegStr $Game HKCU "Software\WoWTermina" "GamePath"
 StrCmp $Game "" autodetect
 StrCpy $InstallAddon 1
 Return
 autodetect:
 IfSilent noClient
 ReadRegStr $1 HKLM "Software\Blizzard Entertainment\World of Warcraft" "InstallPath"
 StrCmp $1 "" defaults
 !insertmacro TryClient "$1\_forever_"
 defaults:
 !insertmacro TryClient "$PROGRAMFILES\World of Warcraft\_forever_"
 !insertmacro TryClient "$PROGRAMFILES64\World of Warcraft\_forever_"
 !insertmacro TryClient "C:\Games\World of Warcraft\_forever_"
 !insertmacro TryClient "C:\Games\WoW Forever"
 noClient:
 StrCpy $Game ""
 Return
 found:
 StrCpy $InstallAddon 1
FunctionEnd
Function SelectGame
 Pop $0
 nsDialogs::SelectFolderDialog "$(Where)" "$Game"
 Pop $0
 StrCmp $0 error finishPick
 ${NSD_SetText} $PathEdit "$0"
 ${NSD_Check} $Opt
 finishPick:
FunctionEnd
Function AddonPage
 !insertmacro MUI_HEADER_TEXT "WoW Forever" "$(Pick)"
 nsDialogs::Create 1018
 Pop $AddonUI
 SetCtlColors $AddonUI F4F0E9 151622
 ${NSD_CreateCheckbox} 8u 14u 275u 14u "$(Pick)"
 Pop $Opt
 SetCtlColors $Opt E5C48E 151622
 ${NSD_Check} $Opt
 ${NSD_CreateLabel} 8u 39u 275u 22u "$(Where)"
 Pop $0
 SetCtlColors $0 F4F0E9 151622
 ${NSD_CreateDirRequest} 8u 64u 275u 16u "$Game"
 Pop $PathEdit
 ${NSD_CreateButton} 8u 87u 95u 17u "$(Browse)"
 Pop $0
 ${NSD_OnClick} $0 SelectGame
 ${NSD_CreateLabel} 8u 119u 275u 16u "Interface\AddOns\WoWTermina"
 Pop $0
 SetCtlColors $0 95CCBD 151622
 nsDialogs::Show
FunctionEnd
Function AddonLeave
 ${NSD_GetState} $Opt $InstallAddon
 StrCmp $InstallAddon 1 0 skip
 ${NSD_GetText} $PathEdit $Game
 Call ValidateClient
 StrCmp $0 1 skip
 MessageBox MB_OK|MB_ICONEXCLAMATION "$(Bad)"
 Abort
 skip:
FunctionEnd
Function CopyAddon
 StrCmp $InstallAddon 1 retry
 DeleteRegValue HKCU "Software\WoWTermina" "GamePath"
 Return
 retry:
 Call ValidateClient
 StrCmp $0 1 0 problem
 StrCpy $Destination "$Game\Interface\AddOns\WoWTermina"
 StrCpy $Backup "$Game\Interface\AddOns\.Termina-previous"
 ClearErrors
 CreateDirectory "$Game\Interface\AddOns"
 IfErrors problem
 IfFileExists "$Backup\*.*" problem
 IfFileExists "$Destination\*.*" 0 fresh
 IfFileExists "$Destination\WoWTermina.toc" 0 problem
 ClearErrors
 Rename "$Destination" "$Backup"
 IfErrors problem
 fresh:
 ClearErrors
 CreateDirectory "$Destination"
 IfErrors undo
 CopyFiles /SILENT "$INSTDIR\app\WoWTermina\WoWTermina.lua" "$Destination"
 IfErrors undo
 CopyFiles /SILENT "$INSTDIR\app\WoWTermina\Clock.tga" "$Destination"
 IfErrors undo
 CopyFiles /SILENT "$INSTDIR\app\WoWTermina\WoWTermina.toc" "$Destination"
 IfErrors undo
 IfFileExists "$Destination\WoWTermina.toc" 0 undo
 IfFileExists "$Destination\WoWTermina.lua" 0 undo
 IfFileExists "$Destination\Clock.tga" 0 undo
 Delete "$Backup\WoWTermina.lua"
 Delete "$Backup\WoWTermina.toc"
 Delete "$Backup\Clock.tga"
 RMDir "$Backup"
 WriteRegStr HKCU "Software\WoWTermina" "GamePath" "$Game"
 StrCpy $Result "$(Ready)"
 Return
 undo:
 Delete "$Destination\WoWTermina.lua"
 Delete "$Destination\WoWTermina.toc"
 Delete "$Destination\Clock.tga"
 RMDir "$Destination"
 Rename "$Backup" "$Destination"
 problem:
 StrCpy $Result "$(FailedAddon)"
 MessageBox MB_RETRYCANCEL|MB_ICONEXCLAMATION "$Result" /SD IDCANCEL IDRETRY retry
FunctionEnd
