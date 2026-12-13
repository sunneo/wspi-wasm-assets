# Wine console 資產授權清單

本目錄的檔案由 Wine 10.0（https://www.winehq.org/ ，原始碼 https://dl.winehq.org/wine/source/10.0/wine-10.0.tar.xz）建置，
Wine 以 GNU LGPL 2.1 或更新版授權。對應原始碼為上述 tarball 加上本專案的建置補丁
（desktop-app/renderer/src/winewasm/wine-native/unix_probe.js 的 PATCHES；unix 與 wineserver 的修改部分皆在其中，可重現）。

| 檔案 | 說明 | 授權 |
|---|---|---|
| unix_min.wasm | Wine ntdll 與 win32u 的 Unix 側（dlls/ntdll/unix、dlls/win32u）加上本專案的 wasmdrv 使用者驅動，編成 wasm32 | LGPL-2.1+ |
| wsrv.wasm | wineserver（server/）編成 wasm32 | LGPL-2.1+ |
| i386-windows/*.dll | Wine 內建 PE：ntdll.dll、kernel32.dll、kernelbase.dll、msvcrt.dll、tzres.dll、apisetschema.dll、win32u.dll、user32.dll、gdi32.dll、imm32.dll、advapi32.dll、sechost.dll、rpcrt4.dll、ucrtbase.dll、ole32.dll、combase.dll、coml2.dll、uxtheme.dll | LGPL-2.1+ |
| nls/*.nls | Wine 的 NLS 資料（nls/ 由 Unicode Consortium 資料產生） | LGPL-2.1+（資料來源：Unicode License） |
| prefix/*.reg | 以原生 wineboot 初始化的前綴登錄檔（內容由 Wine 的 wine.inf 產生） | LGPL-2.1+ |

完整性：manifest.json 記錄每個檔案的大小與 SHA-256，載入端必須驗證。
未列入：任何 Microsoft 程式碼；字型（文字繪製尚未接入）。
