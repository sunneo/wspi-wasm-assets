/*
 * 墊片（shim）：ReactOS 的 <ui/CWaitCursor.h> 是 RAII 的等待游標類別，原檔不在本次下載範圍內。
 * 這裡用最小實作：建構時把游標改成沙漏，解構時還原；IsWaiting() 回報是否有等待中的物件。
 */
#pragma once

#include <windows.h>

class CWaitCursor
{
    HCURSOR m_hOldCursor;

    static LONG& WaitCount()
    {
        static LONG s_count = 0;
        return s_count;
    }

public:
    CWaitCursor() : m_hOldCursor(NULL)
    {
        ++WaitCount();
        m_hOldCursor = SetCursor(LoadCursor(NULL, IDC_WAIT));
    }

    ~CWaitCursor()
    {
        --WaitCount();
        if (m_hOldCursor)
            SetCursor(m_hOldCursor);
    }

    static BOOL IsWaiting()
    {
        return WaitCount() > 0;
    }
};
