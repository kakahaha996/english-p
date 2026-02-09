#include "string_turn.h"
#include<windows.h>
#include<stdlib.h>
#include<string>
wchar_t* charTowchar(const char* chr) {
    // 1. 计算需要的 wchar_t 数组长度
    int len = MultiByteToWideChar(CP_ACP, 0, chr, -1, NULL, 0);
    if (len == 0) return nullptr;

    // 2. 分配内存
    wchar_t* wchar = new wchar_t[len];

    // 3. 转换
    MultiByteToWideChar(CP_ACP, 0, chr, -1, wchar, len);

    return wchar;
}

