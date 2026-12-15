/*
 * 墊片（shim）：MSVC 的 SAL 註解巨集，以及 ReactOS 慣用的混合型別 min／max。
 * 由 build.sh 以 -include 強制引入，所有 C++ 原始碼共用。SAL 巨集全部展開為空，只影響註解用途，不改程式邏輯。
 * 只定義 ATL 標頭與 mspaint 原始碼實際用到的名稱（#ifndef 保護，已存在的定義不覆蓋）。
 * min／max 用函式樣板而非巨集：libstdc++ 的 tr1 標頭與巨集衝突。
 */
#pragma once

#include <sal.h>
#include <algorithm>
#include <type_traits>

template <typename A, typename B>
inline typename std::common_type<A, B>::type min(const A& a, const B& b)
{
    return (a < b) ? a : b;
}

template <typename A, typename B>
inline typename std::common_type<A, B>::type max(const A& a, const B& b)
{
    return (a > b) ? a : b;
}

#ifndef _In_
#define _In_
#endif
#ifndef _In_z_
#define _In_z_
#endif
#ifndef _In_opt_
#define _In_opt_
#endif
#ifndef _In_opt_z_
#define _In_opt_z_
#endif
#ifndef _Inout_
#define _Inout_
#endif
#ifndef _Inout_opt_
#define _Inout_opt_
#endif
#ifndef _Out_opt_
#define _Out_opt_
#endif
#ifndef _Ret_maybenull_
#define _Ret_maybenull_
#endif
#ifndef _Ret_z_
#define _Ret_z_
#endif
#ifndef _Ret_notnull_
#define _Ret_notnull_
#endif
#ifndef _Post_z_
#define _Post_z_
#endif
#ifndef _Outref_result_maybenull_
#define _Outref_result_maybenull_
#endif
#ifndef _Check_return_
#define _Check_return_
#endif
#ifndef _Printf_format_string_
#define _Printf_format_string_
#endif

#ifndef _In_count_
#define _In_count_(...)
#endif
#ifndef _In_reads_
#define _In_reads_(...)
#endif
#ifndef _In_reads_z_
#define _In_reads_z_(...)
#endif
#ifndef _In_reads_opt_
#define _In_reads_opt_(...)
#endif
#ifndef _In_opt_z_count_
#define _In_opt_z_count_(...)
#endif
#ifndef _Out_writes_
#define _Out_writes_(...)
#endif
#ifndef _Out_writes_opt_
#define _Out_writes_opt_(...)
#endif
#ifndef _Out_writes_all_
#define _Out_writes_all_(...)
#endif
#ifndef _Out_writes_to_
#define _Out_writes_to_(...)
#endif
#ifndef _Inout_updates_bytes_opt_
#define _Inout_updates_bytes_opt_(...)
#endif
#ifndef _Post_writable_byte_size_
#define _Post_writable_byte_size_(...)
#endif
#ifndef _Post_writable_size_
#define _Post_writable_size_(...)
#endif
#ifndef _Post_readable_byte_size_
#define _Post_readable_byte_size_(...)
#endif
