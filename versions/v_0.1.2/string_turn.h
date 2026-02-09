#ifndef FUNC_STRING_TURN
#define FUNC_STRING_TURN

int MultiByToUtf8(const char* multi, char* utf8);
int Utf8ToMultiBy(const char* utf8, char* multi);
int Utf8ToUnicode(const char* utf8, wchar_t* unicode);
int UnicodeToUtf8(const wchar_t* unicode, char* utf8);
int MultiByToUnicode(const char* multi, wchar_t* unicode);
int UnicodeToMultiBy(const wchar_t* unicode, char* multi);

#endif // FUNC_STRING_TURN
