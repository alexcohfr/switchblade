#pragma once
#include <windows.h>
#include <stdbool.h>
#include <wchar.h>

static inline bool sb_win_french(void) {
    wchar_t tag[LOCALE_NAME_MAX_LENGTH] = {0};
    DWORD len = GetEnvironmentVariableW(L"SWITCHBLADE_LANGUAGE", tag, ARRAYSIZE(tag));
    if (!len) return PRIMARYLANGID(GetUserDefaultUILanguage()) == LANG_FRENCH;
    return len >= 2 && len < ARRAYSIZE(tag) && _wcsnicmp(tag, L"fr", 2) == 0 &&
           (len == 2 || wcschr(L"-_.@", tag[2]) != NULL);
}
