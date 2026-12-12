# wspi-wasm-assets

執行期才下載的 wasm 相關資產。每個目錄各自帶授權。

## doom/
- doomgeneric（GPL-2.0）與本專案寫的平台層編出的 LLVM IR（.ll，gzip 切片）。
- 完整對應原始碼與建置腳本：`doom/source/doomgeneric-fa-corresponding-source.tar`（內含 BUILD.txt）。
- 遊戲資料為 Freedoom 0.13.0 的 freedoom1.wad（授權見 `doom/licenses/freedoom-COPYING.txt`）。
- `doom/manifest.json` 列出每個切片的大小與 SHA-256。

## doom-2/
- doom/ 加上滑鼠支援的版本（平台層多了 fa_dg_mouse）；其餘內容與授權相同，WAD 不變。舊版應用程式繼續用 doom/。

## wine/
- Wine 10.0（LGPL-2.1+）的 Unix 側與 wineserver 編成 wasm32、內建 PE dll（ntdll／kernel32／kernelbase／msvcrt／tzres／apisetschema）、NLS 資料，以及已啟動前綴的登錄檔（建置機資訊已去識別化）。供 desktop-app 的終端機執行 i386 console 版 .exe。
- 授權清單：`wine/LICENSES.md`；LGPL 全文：`wine/LICENSE-LGPL-2.1.txt`；對應原始碼與建置說明：`wine/source/wine-wasm-corresponding-source.tar`。
- `wine/manifest.json` 列出每個檔案的大小與 SHA-256，載入端必須驗證。
