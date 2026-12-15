#!/bin/sh
# 在 WSL（Ubuntu-22.04）裡由 src/ 重建 sol.exe 與 cards.dll。
# 用法：sh build.sh        （輸出寫到本腳本所在資料夾）
# 需要：i686-w64-mingw32-g++ / gcc / windres。
# 與 ReactOS 建置的差異（全部在暫存副本上做，src/ 保持原樣）：
#   1. 拿掉 rsrc.rc 的 #include <reactos/manifest_exe.rc>（清單檔不需要）。
#   2. #include <reactos/version.rc> 指向 src/shim/reactos/version.rc（空墊片，無版本資源）。
#   3. cards.spec 的匯出表改用 src/shim/cards.def。
#   4. 編譯 cardlib 時定義 __REACTOS__，避開 16 位元 LoadLibrary16 分支（cardbitmaps.cpp）。
#   5. 牌面：只用 cards.rc 的 CARDSTYLE_DEFAULT 區段（res/default，68 張）；res/bavarian 不編入。
set -e
HERE=$(cd "$(dirname "$0")" && pwd)
B=$(mktemp -d)
cp -r "$HERE/src/." "$B/"
cd "$B"

# 1. 清單檔引用拿掉
sed -i '/reactos\/manifest_exe.rc/d' solitaire/rsrc.rc

# 2+5. cards.dll（資源 DLL，sol.exe 以 LoadLibrary("cards.dll") 取牌面位圖）
cd "$B/cards"
i686-w64-mingw32-windres -I"$B/shim" -DCARDSTYLE_DEFAULT cards.rc -O coff -o "$B/res_cards.o"
i686-w64-mingw32-gcc -shared -O2 -DCARDSTYLE_DEFAULT -I. -I"$B/shim" cards.c "$B/res_cards.o" "$B/shim/cards.def" \
    -Wl,--kill-at -Wl,--no-insert-timestamp -o "$HERE/cards.dll" -luser32 -lgdi32 -lmsvcrt -lkernel32

# sol.exe
cd "$B/solitaire"
i686-w64-mingw32-windres -I"$B/shim" -DLANGUAGE_EN_US rsrc.rc -O coff -o "$B/res_sol.o"
i686-w64-mingw32-g++ -std=gnu++11 -O2 -mwindows -municode -D__REACTOS__ -DUNICODE -D_UNICODE \
    -I. -I"$B/cardlib" -include "$B/shim/compat.h" \
    solcreate.cpp solgame.cpp solitaire.cpp solundo.cpp \
    "$B"/cardlib/cardbitmaps.cpp "$B"/cardlib/cardbutton.cpp "$B"/cardlib/cardcolor.cpp \
    "$B"/cardlib/cardcount.cpp "$B"/cardlib/cardlib.cpp "$B"/cardlib/cardregion.cpp \
    "$B"/cardlib/cardrgndraw.cpp "$B"/cardlib/cardrgnmouse.cpp "$B"/cardlib/cardstack.cpp \
    "$B"/cardlib/cardwindow.cpp "$B"/cardlib/dropzone.cpp \
    "$B/res_sol.o" -o "$HERE/sol.exe" \
    -static-libgcc -static-libstdc++ -Wl,--no-insert-timestamp \
    -lcomctl32 -ladvapi32 -lshell32 -luser32 -lgdi32 -lkernel32

ls -l "$HERE/sol.exe" "$HERE/cards.dll"
i686-w64-mingw32-objdump -p "$HERE/sol.exe" | grep 'DLL Name'
rm -rf "$B"
