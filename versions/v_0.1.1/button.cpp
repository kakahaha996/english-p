#include<cstdio>
#include<iostream>
#include<graphics.h>
#include<fstream>
#include<cctype>
#include<codecvt>
#include<time.h>
#include"string_turn.h"
using namespace std;
const int _nummax = 10000;
ExMessage _msg = { 0 };
void msg_0() {
	_msg.message = 0;
}
//»æÖÆ°´Å¥------------------------------------------------------------------//
bool inArea(int mx, int my, int x, int y, int w, int h) {
	if (mx > x && mx<x + w && my>y && my < y + h) {
		return true;
	}
	else {
		return false;
	}
}

bool button(int x, int y, int w, int h, const char* text) {
	if (inArea(_msg.x, _msg.y, x, y, w, h)) {
		setfillcolor(RGB(130, 130, 130));
	}
	else {
		setfillcolor(RGB(190, 190, 190));
	}
	setbkmode(TRANSPARENT);
	fillroundrect(x, y, x + w, y + h, 5, 5);
	settextstyle(48, 0, "Î¢ÈíÑÅºÚ");
	settextcolor(BLACK);
	outtextxy(x + (w - textwidth(text)) / 2, y + (h - textheight(text)) / 2, text);
	if (_msg.message == WM_LBUTTONDOWN && inArea(_msg.x, _msg.y, x, y, w, h)) {
		return true;
	}
	return false;
}
bool check_vkcode(int vkcode) {
	if (_msg.vkcode == vkcode) {
		return true;
	}
	else {
		return false;
	}
}
bool check_mes(int mes) {
	if (_msg.message == mes) {
		return true;
	}
	else {
		return false;
	}
}

bool _peekmessage(int vkcode) {
	if (peekmessage(&_msg, vkcode)) {
		return true;
	}
	else {
		return false;
	}
}
int get_vkcode() {
	_peekmessage(EX_KEY);
	return _msg.vkcode;
}
int get_mes() {
	return _msg.message;
}