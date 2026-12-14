# Wine console 資產授權清單

本目錄的檔案由 Wine 10.0（https://www.winehq.org/ ，原始碼 https://dl.winehq.org/wine/source/10.0/wine-10.0.tar.xz）建置，
Wine 以 GNU LGPL 2.1 或更新版授權。對應原始碼為上述 tarball 加上本專案的建置補丁
（desktop-app/renderer/src/winewasm/wine-native/unix_probe.js 的 PATCHES；unix 與 wineserver 的修改部分皆在其中，可重現）。

| 檔案 | 說明 | 授權 |
|---|---|---|
| unix_min.wasm | Wine ntdll 與 win32u 的 Unix 側（dlls/ntdll/unix、dlls/win32u）加上本專案的 wasmdrv 使用者驅動，編成 wasm32 | LGPL-2.1+ |
| wsrv.wasm | wineserver（server/）編成 wasm32 | LGPL-2.1+ |
| i386-windows/*.dll | Wine 內建 PE：ntdll.dll、kernel32.dll、kernelbase.dll、msvcrt.dll、tzres.dll、apisetschema.dll、win32u.dll、user32.dll、gdi32.dll、imm32.dll、advapi32.dll、sechost.dll、rpcrt4.dll、ucrtbase.dll、ole32.dll、combase.dll、coml2.dll、uxtheme.dll、comdlg32.dll、winspool.drv、compstui.dll、comctl32.dll、shell32.dll、shcore.dll、shlwapi.dll | LGPL-2.1+ |
| nls/*.nls | Wine 的 NLS 資料（nls/ 由 Unicode Consortium 資料產生） | LGPL-2.1+（資料來源：Unicode License） |
| prefix/*.reg | 以原生 wineboot 初始化的前綴登錄檔（內容由 Wine 的 wine.inf 產生） | LGPL-2.1+ |
| fonts/LiberationSans／Serif／Mono-*.ttf | Liberation Fonts 2.1.5（Red Hat／Google；Debian fonts-liberation2）；Arial／Times New Roman／Courier New 的替代 | SIL OFL 1.1（全文：fonts/licenses/LICENSE-liberation.txt） |
| fonts/DejaVuSans*.ttf | DejaVu Sans（Bitstream Vera 衍生）；後備字形 | DejaVu 授權（Bitstream Vera 條款＋公有領域增補，全文：fonts/licenses/LICENSE-dejavu.txt） |
| fonts/NotoSansCJKtc-Regular.otf | Noto Sans CJK TC（Google／Adobe）的子集：Latin、常用標點與全形、Big5 第一級字（6008 字元）；由 fonttools pyftsubset 產生 | SIL OFL 1.1（全文：fonts/licenses/LICENSE-noto-cjk.txt） |

字型來源：Debian 套件 fonts-liberation、fonts-dejavu-core、fonts-noto-cjk（本機安裝檔，未修改，僅 Noto 做子集化）。
完整性：manifest.json 記錄每個檔案的大小與 SHA-256，載入端必須驗證。
未列入：任何 Microsoft 程式碼或 Microsoft 字型（Tahoma、MS Sans Serif、Courier New 等皆以上列替代字型取代）。

## FreeType

unix_min.wasm 內含 FreeType 2.13.3，以 FreeType License（FTL，全文：fonts/licenses/LICENSE-freetype-FTL.txt）使用。
Portions of this software are copyright © 2024 The FreeType Project (www.freetype.org). All rights reserved.

對應原始碼與建置說明：source/wine-wasm-corresponding-source.tar。
