#include "log.h"
#include <shlwapi.h>
#include <stdio.h>
#include <stdarg.h>

#pragma comment(lib, "shlwapi.lib")

// 临界区和初始化状态
static CRITICAL_SECTION cs;
static bool csInitialized = false;

// 日志级别转字符串
static LPCTSTR LogLevelToString(LogLevel level)
{
	switch (level)
	{
	case LOG_INFO: return TEXT("INFO");
	case LOG_WARN: return TEXT("WARN");
	case LOG_ERROR: return TEXT("ERROR");
	default: return TEXT("UNKNOWN");
	}
}

// 初始化日志系统
void InitLog()
{
	if (!csInitialized)
	{
		InitializeCriticalSection(&cs);
		csInitialized = true;
	}
}

// 释放日志系统
void UninitLog()
{
	if (csInitialized)
	{
		DeleteCriticalSection(&cs);
		csInitialized = false;
	}
}

// 获取日志文件路径，放在当前模块目录下
static void GetLogFilePath(TCHAR* tszLogPath, size_t maxLen)
{
	TCHAR tszDllPath[MAX_PATH] = {0};
	GetModuleFileName(nullptr, tszDllPath, MAX_PATH);

	TCHAR tszDirPath[MAX_PATH] = {0};
	_tcscpy_s(tszDirPath, tszDllPath);
	PathRemoveFileSpec(tszDirPath);



	_tcscpy_s(tszLogPath, maxLen, tszDirPath);
	PathAppend(tszLogPath, TEXT("urlmon_hijack.log"));
}

//void PrintLog(LogLevel level, LPCTSTR tszFormat, ...)
//{
//	TCHAR tszLogPath[MAX_PATH] = {0};
//	GetLogFilePath(tszLogPath, MAX_PATH);
//	EnterCriticalSection(&cs);
//#ifdef _UNICODE
//	FILE* f = nullptr;
//	errno_t err = _wfopen_s(&f, tszLogPath, L"a, ccs=UTF-8");
//#else
//FILE* f = nullptr;
//errno_t err = fopen_s(&f, tszLogPath, "a");
//#endif
//
//	if (err != 0 || f == nullptr)
//	{
//		OutputDebugString(TEXT("打开日志文件失败\n"));
//		return;
//	}
//	 
//#ifdef _UNICODE
//	fwprintf(f, tszFormat);
//#else
//fprintf(f, tszFormat);
//#endif
//
//	fclose(f);
//	LeaveCriticalSection(&cs);
//}
void PrintLog(LogLevel level, LPCTSTR tszFormat, ...)
{
    EnterCriticalSection(&cs); // 加锁保护

    TCHAR tszLogPath[MAX_PATH] = { 0 };
    GetLogFilePath(tszLogPath, MAX_PATH);

#ifdef _UNICODE
    FILE* f = nullptr;
    if (_wfopen_s(&f, tszLogPath, L"a, ccs=UTF-8") != 0 || f == nullptr)
    {
        OutputDebugString(_T("打开日志文件失败\n"));
        LeaveCriticalSection(&cs);
        return;
    }
#else
    FILE* f = nullptr;
    if (fopen_s(&f, tszLogPath, "a") != 0 || f == nullptr)
    {
        OutputDebugString(_T("打开日志文件失败\n"));
        LeaveCriticalSection(&cs);
        return;
    }
#endif

    SYSTEMTIME st;
    GetLocalTime(&st);

#ifdef _UNICODE
    wchar_t szContent[2048] = { 0 };
    va_list args;
    va_start(args, tszFormat);
    int ret = _vsnwprintf_s(szContent, _countof(szContent), _TRUNCATE, tszFormat, args);
    va_end(args);

    if (ret < 0)
    {
        wcscpy_s(szContent, L"格式化日志失败");
    }

    fwprintf(f, L"[%04d-%02d-%02d %02d:%02d:%02d][%ls] %s\n",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
        LogLevelToString(level),
        szContent);
#else
    char szContent[2048] = { 0 };
    va_list args;
    va_start(args, tszFormat);
    int ret = vsnprintf(szContent, sizeof(szContent), tszFormat, args);
    va_end(args);

    if (ret < 0)
    {
        strcpy_s(szContent, "格式化日志失败");
    }

    fprintf(f, "[%04d-%02d-%02d %02d:%02d:%02d][%s] %s\n",
        st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond,
        LogLevelToString(level),
        szContent);
#endif

    fclose(f);
    LeaveCriticalSection(&cs); // 解锁
}


