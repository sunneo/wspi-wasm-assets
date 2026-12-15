/* 墊片（只給 sol.exe 的 C++ 編譯用，以 -include 強制帶入）：
 * ReactOS 的 C++ 環境提供的兩樣東西在 MinGW 上缺少：
 *   - 全域的 min／max（來自 std，ReactOS 的 <algorithm> 會把它們引入全域）
 *   - STATUS_WAIT_0（ReactOS 的 ntstatus 定義；這裡等同 WAIT_OBJECT_0，cardlib 只拿它跟 WaitForSingleObject 的結果比較）
 */
#ifndef FA_SOL_COMPAT_H
#define FA_SOL_COMPAT_H

#include <windows.h>
#include <algorithm>

using std::min;
using std::max;

#ifndef STATUS_WAIT_0
#define STATUS_WAIT_0 WAIT_OBJECT_0
#endif

#endif
