dlls={'shell32':'ShellExecuteW','kernel32':'LoadLibraryExW ExitProcess GetModuleHandleW MultiByteToWideChar WideCharToMultiByte CreateThread CloseHandle','user32':'RegisterClassW CreateWindowExW ShowWindow GetMessageW TranslateMessage DispatchMessageW DefWindowProcW PostQuitMessage SendMessageW PostMessageW SetWindowTextW GetWindowTextW EnableWindow GetFocus SetFocus SetWindowPos LoadCursorW LoadIconW IsDialogMessageW','gdi32':'CreateFontW','winhttp':'WinHttpOpen WinHttpConnect WinHttpOpenRequest WinHttpSetTimeouts WinHttpSetOption WinHttpSendRequest WinHttpReceiveResponse WinHttpQueryHeaders WinHttpReadData WinHttpCloseHandle'}
dlls.update({'bcrypt':'BCryptGenRandom BCryptOpenAlgorithmProvider BCryptCloseAlgorithmProvider BCryptHash BCryptImportKeyPair BCryptVerifySignature BCryptDestroyKey','crypt32':'CryptStringToBinaryW CryptBinaryToStringW','ws2_32':'WSAStartup WSACleanup socket bind listen getsockname accept closesocket recv send select setsockopt','advapi32':'RegGetValueW RegSetKeyValueW'})
dlls['kernel32']+=' GetSystemTimeAsFileTime GetLastError GetTickCount64'
dlls['user32']+=' CreateIconFromResourceEx MessageBoxW'
dlls['gdi32']+=' CreateSolidBrush SetTextColor SetBkColor CreateDIBSection'
dlls['kernel32']+=' CreateFileW ReadFile GetFileSize LocalFree Sleep CreateMutexW'
dlls['crypt32']+=' CryptProtectData CryptUnprotectData'
dlls['advapi32']+=' RegDeleteKeyValueW'
dlls['comdlg32']='GetOpenFileNameW'
dlls['user32']+=' GetClientRect GetKeyState RegisterHotKey UnregisterHotKey IsWindowVisible IsIconic SetForegroundWindow MoveWindow BeginPaint EndPaint DrawTextW FillRect InvalidateRect GetDlgCtrlID GetSystemMetrics GetWindowRect'
dlls['gdi32']+=' SelectObject SetBkMode SetStretchBltMode StretchDIBits DeleteObject'
dlls["ole32"]="CreateStreamOnHGlobal GetHGlobalFromStream"
dlls["gdiplus"]="GdiplusStartup GdiplusShutdown GdipCreateBitmapFromGdiDib GdipSaveImageToStream GdipDisposeImage"
dlls["kernel32"]+=" GlobalLock GlobalUnlock GlobalSize"
dlls["kernel32"]+=" GetTempPathW WriteFile CreateDirectoryW DeleteFileW RemoveDirectoryW FlushFileBuffers"
dlls["user32"]+=" RegisterClipboardFormatW GetClipboardData IsClipboardFormatAvailable OpenClipboard CloseClipboard"
dlls["user32"]+=" CreatePopupMenu AppendMenuW TrackPopupMenu DestroyMenu"
dlls["winsqlite3"]="sqlite3_open16 sqlite3_close sqlite3_prepare_v2 sqlite3_step sqlite3_finalize sqlite3_bind_int sqlite3_bind_blob sqlite3_column_int sqlite3_column_bytes sqlite3_column_blob"
dlls["shell32"]+=" SHGetFolderPathW"
dlls["kernel32"]+=" CopyFileW GetLocalTime MoveFileExW"
dlls["comdlg32"]+=" GetSaveFileNameW"
dlls["user32"]+=" SetTimer KillTimer"
import sys
if '--wizard' in sys.argv:
 dlls={
 'kernel32':'ExitProcess GetModuleHandleW GetEnvironmentVariableW SetEnvironmentVariableW GetFileAttributesW CloseHandle GetExitCodeProcess WaitForSingleObject CreateProcessW GetLastError CreateMutexW SetDefaultDllDirectories',
 'user32':'RegisterClassW CreateWindowExW ShowWindow GetMessageW TranslateMessage DispatchMessageW DefWindowProcW PostQuitMessage SendMessageW SetWindowTextW EnableWindow GetFocus SetFocus LoadCursorW IsDialogMessageW CreateIconFromResourceEx GetClientRect GetKeyState BeginPaint EndPaint DrawTextW FillRect InvalidateRect GetSystemMetrics GetWindowRect SetTimer KillTimer GetCursorPos WindowFromPoint SystemParametersInfoW MessageBoxW',
 'gdi32':'CreateFontW CreateSolidBrush SetTextColor SetBkColor SelectObject SetBkMode SetStretchBltMode StretchDIBits DeleteObject CreateCompatibleDC CreateCompatibleBitmap BitBlt DeleteDC',
 'shell32':'ShellExecuteW SHBrowseForFolderW SHGetPathFromIDListW',
 'ole32':'CoInitializeEx CoUninitialize CoTaskMemFree',
 'advapi32':'RegSetKeyValueW'}
with open('imports.s','w') as f:
 def emit(s):print(s,file=f)
 emit('\n.text')
 for d,names in dlls.items():
  for n in names.split():emit(f'{n}: jmp *ptr{n}(%rip)')
 emit('.section .idata$2,"dw"')
 for d in dlls:emit(f'.rva ilt{d}\n.long 0,0\n.rva name{d},iat{d}')
 for j,tag in [(4,'ilt'),(5,'iat')]:
  emit(f'.section .idata${j},"dw"')
  for d,names in dlls.items():
   emit(tag+d+':')
   for n in names.split():
    if j==5:emit('ptr'+n+':')
    emit(f'.rva fn{n}\n.long 0')
   emit('.quad 0')
 emit('.section .idata$6,"dw"')
 for d,names in dlls.items():
  emit(f'name{d}: .asciz "{d}.dll"')
  for n in names.split():emit(f'.balign 2\nfn{n}: .short 0\n.asciz "{n}"')
with open('imports.s','a') as f:
 print('''.section .rdata,"dr"
.globl image,iconData,iconEnd
image: .incbin "banner.bin"
iconData: .incbin "icon.png"
iconEnd:''',file=f)
with open('imports.s','a') as f:
 print('''.section .rsrc,"dr"
wizardResourceRoot:
.long 0,0,0
.short 0,2
.long 3,0x80000020,14,0x80000038
.long 0,0,0
.short 0,1
.long 1,0x80000050
.long 0,0,0
.short 0,1
.long 1,0x80000068
.long 0,0,0
.short 0,1
.long 1033,128
.long 0,0,0
.short 0,1
.long 1033,144
.rva png
.long pngEnd-png,0,0
.rva group
.long 20,0,0
group:
.short 0,1,1,0,0,1,32
.long pngEnd-png
.short 1
png: .incbin "icon.png"
pngEnd:''',file=f)
with open('imports.s','a') as f:
 if '--wizard' not in sys.argv: print('.section .rdata,"dr"\n.globl faces\nfaces: .incbin "faces.bin"',file=f)
