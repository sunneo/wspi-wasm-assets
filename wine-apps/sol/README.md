# 接龍 sol.exe（ReactOS Solitaire）— Wine 資產包（L1）

## 結論（實測，無頭執行）
- 視窗畫出（640×512，選單 Game／Help）；牌面正確（7♣、2♦、J♦、7♥、8♣、7♦、3♣ 等，牌背與背景正常）。
- 點牌堆發牌：點左上角牌堆後，廢牌堆出現 6♠。
- 拖牌：把 7♥ 拖到 8♣ 上，7♥ 正確疊在 8♣ 之下，原牌堆露出牌背。
- 缺 DLL：無。`sol.exe` 只匯入系統 DLL（ADVAPI32、COMCTL32、GDI32、KERNEL32、msvcrt、SHELL32、USER32）；`libgcc`／`libstdc++` 已靜態連結。
- **需要 leader 注意**：`cards.dll` 不能只放在應用程式資料夾或 `files` 橋接。見下方「cards.dll 的載入方式」。

## 檔案
| 檔案 | 說明 |
|---|---|
| `sol.exe` | 接龍主程式（i686，GUI，Unicode，英文介面）。sha256 `16e2b8fb0b27132a6d93ddfa2d519639395d46b74722f549c1e5c006d2ae5b50` |
| `cards.dll` | 牌面資源 DLL（68 張 default 牌面位圖，ids 1–68）。sha256 `3beabca0ff4027c7658fe1dc066065e8862931d660110428921043473dc51a78` |
| `build.sh` | 在 WSL（Ubuntu-22.04）由 `src/` 重建上面兩個檔案。連續兩次建置的 sha256 相同。 |
| `src/solitaire/` | ReactOS `base/applications/games/solitaire`（原樣，含 `lang/`） |
| `src/cardlib/` | ReactOS `sdk/lib/3rdparty/cardlib`（原樣） |
| `src/cards/` | ReactOS `dll/win32/cards`（原樣，含 `res/default/` 68 張；`res/bavarian/` 也一併複製但建置不用） |
| `src/shim/` | 建置墊片（見下） |
| `licenses/` | 授權全文（見下） |

上游來源：GitHub `reactos/reactos` 的 `master`，共 140 個檔案，每個檔案的 git blob sha1 與 tree 一致。

## 建置
```
sh build.sh      # 在 WSL 裡執行，輸出寫回本資料夾
```
需要 `i686-w64-mingw32-g++`、`i686-w64-mingw32-gcc`、`i686-w64-mingw32-windres`。

## 與 ReactOS 建置的差異（全部在暫存副本做，`src/` 原樣）
1. 拿掉 `solitaire/rsrc.rc` 的 `#include <reactos/manifest_exe.rc>`（清單檔不需要）。
2. `#include <reactos/version.rc>` 指向 `src/shim/reactos/version.rc`（空檔，沒有版本資源）。
3. `cards.spec` 的匯出表改用 `src/shim/cards.def`（stdcall 修飾名，`--kill-at` 去掉 `@N`）。
4. 編譯 cardlib 時定義 `__REACTOS__`，避開 16 位元 `LoadLibrary16` 分支（`cardbitmaps.cpp`）。
5. `src/shim/compat.h` 以 `-include` 帶入：提供全域 `min`／`max`（來自 std）與 `STATUS_WAIT_0`（等同 `WAIT_OBJECT_0`）。
6. 牌面只用 `cards.rc` 的 `CARDSTYLE_DEFAULT` 區段；`res/bavarian` 不編入。
7. 語言用 `LANGUAGE_EN_US`（與 calc 一致）。若要繁中介面，改 `-DLANGUAGE_ZH_TW` 並確認 `lang/zh-TW.rc` 能被 windres 處理（未測）。
8. 連結旗標 `-municode`（ReactOS 的 `_tWinMain` 在 UNICODE 下為 `wWinMain`）；`-Wl,--no-insert-timestamp` 讓輸出可重現。

## cards.dll 的載入方式（重要）
- 無頭實測：把 `cards.dll` 放在 `msg.files`（宿主 `/tmp/work/cards.dll`，cwd `/work`）時，`LoadLibrary("cards.dll")` 找到檔案但映射失敗，回報 `EBADF`（`NtCreateSection`／`NtMapViewOfSection`），沒有顯示牌面。不放 `cards.dll` 時 sol.exe 跳出「Error loading cards.dll (32bit)」。
- 執行時期的 DLL 只能從覆蓋層（`overlays`）映射，也就是資產中的 `i386-windows/` 那一組（`worker_entry.js` 的 `dllTree`／`dllTree2`，掛在 `/wineprefix/drive_c/windows/system32` 與 `/usr/lib/wine/i386-windows`）。

## 授權
| 部分 | 檔頭／說明 | 採用的授權文字 |
|---|---|---|
| `src/cards/`（cards.c、cards.h、cards.rc） | LGPL-2.1 或之後版本 | `licenses/LGPL-2.1.txt` |
| `src/cards/COPYING`（牌面圖來源說明） | 圖片作者說明可自由使用 | 原檔保留 |
| `src/solitaire/` | 檔頭寫 `LICENSE: See COPYING in top level directory`（ReactOS 的頂層 COPYING 為 GPL-2.0） | `licenses/GPL-2.0.txt`，ReactOS 頂層原文見 `licenses/COPYING.reactos-toplevel-GPL-2.0.txt` |
| `src/cardlib/` | 原作者 J Brown 2001 寫 Freeware，ReadMe 寫「可用、請註明出處」；ReactOS 收錄的檔案多數沒有授權檔頭。**授權未完全確定**，建議 leader 確認。 | 同 ReactOS 頂層 GPL-2.0（暫定，待確認） |

## 測試（無頭）
- 步驟：`[x,y]` 點擊（自動加視窗邊框位移 (3,29)）、`[x1,y1,x2,y2]` 拖曳、`{"k":vk}` 按鍵、`{"shot":1}` 截圖、`{"wait":ms}` 等待。
- 結果截圖：`sol-01-start.png`（開始）、`sol-02-after-stock-click.png`（點牌堆後）、`sol-03-after-drag-7H-onto-8C.png`（拖牌後）。截圖不在本包內。
