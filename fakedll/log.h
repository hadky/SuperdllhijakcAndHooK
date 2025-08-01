#pragma once

#include <Windows.h>
#include <tchar.h>

// 日志级别枚举
enum LogLevel
{
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
};

// 初始化日志系统（初始化临界区）
void InitLog();

// 释放日志系统（删除临界区）
void UninitLog();

// 写日志函数，线程安全
//void PrintLog(LogLevel level, LPCTSTR tszFormat, ...);
//void PrintLog(int level, const wchar_t* format, ...);
//void PrintLog(LogLevel level, LPCTSTR tszFormat, ...);
void PrintLog(LogLevel level, LPCTSTR tszFormat, ...);