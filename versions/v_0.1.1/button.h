#ifndef FUNC_BUTTION
#define FUNC_BUTTION

const int _nummax = 10000;

bool inArea(int mx, int my, int x, int y, int w, int h);
bool button(int x, int y, int w, int h, const char* text);
bool check_vkcode(int vkcode);
bool check_mes(int mes);
bool _peekmessage(int vkcode);
void msg_0();
int get_vkcode();
int get_mes();

#endif // FUNC_BUTTION
