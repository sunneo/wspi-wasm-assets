/*
 * 墊片（shim）：mingw 的 <mapi.h> 沒有寬字元（W）版結構。main.cpp 的 OpenMailer 只用到
 * MapiFileDescW、MapiRecipDescW、MapiMessageW 與 lpMapiMessageW；這裡依 MAPI 規格補上，
 * 其餘宣告交給 mingw 原本的 mapi.h（#include_next）。
 */
#pragma once

#include_next <mapi.h>

#ifndef _MAPI_W_SHIM
#define _MAPI_W_SHIM

typedef struct
{
    ULONG ulReserved;
    ULONG ulRecipClass;
    LPWSTR lpszName;
    LPWSTR lpszAddress;
    ULONG ulEIDSize;
    LPVOID lpEntryID;
} MapiRecipDescW, *lpMapiRecipDescW;

typedef struct
{
    ULONG ulReserved;
    ULONG flFlags;
    ULONG nPosition;
    LPWSTR lpszPathName;
    LPWSTR lpszFileName;
    LPVOID lpFileType;
} MapiFileDescW, *lpMapiFileDescW;

typedef struct
{
    ULONG ulReserved;
    LPWSTR lpszSubject;
    LPWSTR lpszNoteText;
    LPWSTR lpszMessageType;
    LPWSTR lpszDateReceived;
    LPWSTR lpszConversationID;
    FLAGS flFlags;
    lpMapiRecipDescW lpOriginator;
    ULONG nRecipCount;
    lpMapiRecipDescW lpRecips;
    ULONG nFileCount;
    lpMapiFileDescW lpFiles;
} MapiMessageW, *lpMapiMessageW;

#endif /* _MAPI_W_SHIM */
