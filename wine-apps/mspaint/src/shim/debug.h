/*
 * 墊片（shim）：ReactOS 的 <debug.h>（DPRINT／ASSERT 巨集）。原檔不在下載範圍內。
 * 這裡只保留 ASSERT 對應 assert，DPRINT 系列全部關掉。
 */
#pragma once

#include <assert.h>

#ifndef ASSERT
#define ASSERT(x) assert(x)
#endif

#ifndef UNREACHABLE
#define UNREACHABLE __builtin_unreachable()
#endif

#define DPRINT(...) ((void)0)
#define DPRINT1(...) ((void)0)
#define DPRINT2(...) ((void)0)
#define DPRINT3(...) ((void)0)
#define DPRINT4(...) ((void)0)
