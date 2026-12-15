/*
 * 墊片（shim）：ReactOS 的 <pseh/pseh2.h> 結構化例外處理巨集，只實作 atlcom.h 用到的
 * _SEH2_TRY / _SEH2_FINALLY / _SEH2_END。ATL 標頭來自 reactos/reactos master（LGPL-2.0+），
 * 這個墊片不是 ReactOS 原檔，改用 C++ try/catch 與 std::exception_ptr 重現「不論成功失敗都執行 finally」。
 */
#pragma once

#include <exception>

#define _SEH2_TRY \
    { \
        std::exception_ptr __seh2_exc_ptr; \
        try

#define _SEH2_FINALLY \
        catch (...) { __seh2_exc_ptr = std::current_exception(); } \
        {

#define _SEH2_END \
        } \
        if (__seh2_exc_ptr) std::rethrow_exception(__seh2_exc_ptr); \
    }
