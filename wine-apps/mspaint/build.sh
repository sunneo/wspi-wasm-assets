#!/bin/sh
# 在 WSL（Ubuntu-22.04，已有 i686-w64-mingw32-g++ 與 windres）裡由 src/ 建置 mspaint.exe。
# 用法：sh build.sh [輸出目錄，預設為本腳本所在目錄]
# 來源：ReactOS base/applications/mspaint（LGPL-2.0-or-later）與 sdk/lib/atl 標頭（LGPL-2.0-or-later）。
# src/shim/ 內的墊片為本次新增（非 ReactOS 原檔）：pseh/pseh2.h、ui/CWaitCursor.h、debug.h、reactos/version.rc。
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=${1:-$HERE}
SRC="$HERE/src"
mkdir -p "$OUT"
B=$(mktemp -d)
CXX=i686-w64-mingw32-g++
RC=i686-w64-mingw32-windres
CXXFLAGS="-std=gnu++17 -O2 -DNDEBUG -DUNICODE -D_UNICODE -DINITGUID -DLANGUAGE_EN_US -D_WIN32_WINNT=0x0601 -DWINVER=0x0601 -D_WIN32_IE=0x0600 -I$SRC -I$SRC/atl -I$SRC/shim -include $SRC/shim/compat.h"

# 資源（含 manifest、圖示、語言包 en-US）
$RC -I$SRC -I$SRC/shim -I$SRC/atl -DLANGUAGE_EN_US $SRC/rsrc.rc -O coff -o $B/rsrc.res

# 編譯各原始碼（清單取自 ReactOS CMakeLists.txt 的 SOURCE，precomp.h 由各檔自行引入）
for f in canvas dialogs dib drawing fullscreen history main miniature mouse palette palettemodel registry selectionmodel sizebox textedit toolbox toolsettings toolsmodel; do
    $CXX $CXXFLAGS -c $SRC/$f.cpp -o $B/$f.o
done

# 連結：C++ 執行期靜態連入，避免另外需要 libstdc++-6.dll
$CXX -municode -Wl,--no-insert-timestamp -static-libgcc -static-libstdc++ -mwindows -s -o $OUT/mspaint.exe $B/*.o $B/rsrc.res \
    -lcomctl32 -lcomdlg32 -lshell32 -lshlwapi -luser32 -lgdi32 -ladvapi32 -lole32 -loleaut32 -luuid \
    -lgdiplus -lmsimg32 -lmapi32
rm -rf "$B"
echo "built: $OUT/mspaint.exe"
