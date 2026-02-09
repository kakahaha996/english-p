#include<cstdio>
#include<iostream>
#include<graphics.h>
#include<fstream>
#include<cctype>
#include<codecvt>
#include<time.h>
#include"string_turn.h"
#include"button.h"
using namespace std;
static std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> converter;
const int gh = 640, gw = 480, nummax = 10000, wordlimit = 30;
int  page = 0, wordindex = 0, wordnum = 0, filenum = 0, score = 0, all_word_count = 0, starttime = 0, pasttime = 0, pass_word_num = 0;
char _input[nummax]="", _output[nummax] = "初始化单词", show_text[nummax], wordcompare[nummax], dicprepare[nummax], _input_show[nummax];
const char* version = "v_0.1.1";
ExMessage msg = { 0 };
struct _index_struct{
	char en[nummax]=" ";
	char zh[nummax]=" ";
};
_index_struct _dic[nummax];
struct _file_struct {
	char address[nummax] = " ";
	int status = 0;
};
_file_struct _file_open[nummax];
void readstring(char a[nummax], const char b[nummax]) {
	for (int i = 0; i < strlen(a); i++) a[i] = UNDEFINE_ALTERNATE;
	for (int i = 0; i < strlen(b); i++) a[i] = b[i];
}
void readstring_s(char a[nummax], string b) {
	for (int i = 0; i < strlen(a); i++) a[i] = UNDEFINE_ALTERNATE;
	for (int i = 0; i < b.size(); i++) a[i] = b[i];
}
void readstring_enword(char a[nummax], const char b[nummax]) {
	for (int i = 0; i < strlen(a); i++) a[i] = UNDEFINE_ALTERNATE;
	int j=0;
	for (int i = 0; i < strlen(b); i++) {
		if ((b[i] >= 'a' && b[i] <= 'z') || (b[i] >= 'A' && b[i] <= 'Z')||b[i]==32) {
			a[j] = b[i];
			j++;
		}
	}
	a[strlen(a)] = '\0';
	while (a[strlen(a) - 1] == 32) {
		a[strlen(a) - 1] = '\0';
	}
}
void readstring_alter(char a[nummax], const char b[nummax]) {
	for (int i = 0; i < strlen(a); i++) a[i] = UNDEFINE_ALTERNATE;
	int j = 0;
	for (int i = 0; i < strlen(b); i++) {
		if ((b[i] != '?')) {
			a[j] = b[i];
			j++;
		}
	}
	a[strlen(a)] = '\0';
	while (a[strlen(a) - 1] == 32) {
		a[strlen(a) - 1] = '\0';
	}
}
void substr(const char* src, int start, int len, char* dest) {//----------------------ai生成的substr------------------------//
	int i;
	for (i = 0; i < len && src[start + i] != '\0'; ++i) {
		dest[i] = src[start + i];
	}
	dest[i] = '\0'; 
}
int sturni(char s[nummax]) {
	int n=0;
	for (int i = 0; i < strlen(s); i++) {
		if (s[i] >= '0' && s[i] <= '9') {
			n *= 10;
			n += s[i] - '1' + 1;
		}
	}
	return n;
}
void to_upper(char __s[nummax],const char s[nummax]) {
	for (int i = 0; i < strlen(s); i++) {
		if (s[i] >= 'a' && s[i] <= 'z') {
			__s[i] = s[i] - 'a' + 'A';
		}
		else {
			__s[i] = s[i];
		}
	}
	__s[strlen(s)] = '\0';
}
void to_lower(char __s[nummax], const char s[nummax]) {
	for (int i = 0; i < strlen(s); i++) {
		if (s[i] >= 'A' && s[i] <= 'Z') {
			__s[i] = s[i] - 'A' + 'a';
		}
		else {
			__s[i] = s[i];
		}
	}
	__s[strlen(s)] = '\0';
}
//执行函数------------------------------------------------------------------//
void readfile(const char file_address[nummax]) {
	ifstream __fin;
	__fin.open(file_address);
	if(!__fin.is_open()){
		cout << "文件读取失败" << endl;
	}
	else {
		char __s[nummax];
		__fin.getline(__s, nummax);
		int __n = sturni(__s);
		for (int i = all_word_count+1; i <= all_word_count + __n; i++) {
			__fin.getline(__s, nummax);
			readstring_enword(_dic[i].en, __s);
			printf("单词%d：%s\n", i,_dic[i].en);
		}
		for (int i = all_word_count + 1; i <= all_word_count + __n; i++) {
			__fin.getline(__s, nummax);
			readstring_alter(_dic[i].zh, __s);
			printf("单词中文%d：%s\n", i, _dic[i].zh);
		}
		all_word_count += __n;
		printf("新加单词数量：%d\n", __n);
		printf("总单词数量：%d\n", all_word_count);
	}
}
void preparation() {
	for(int i=1;i<=4;i++){
	sprintf_s(show_text, sizeof(show_text), "vocabularies/word%d_GBK.txt", i);
	readstring(_file_open[i].address, show_text);
	filenum++;
	}
}
void file_preparation() {
	for (int i = 1; i <= all_word_count; i++) {
		readstring(_dic[i].en, " ");
		readstring(_dic[i].zh, " ");
	}
	all_word_count = 0;
	for (int i = 1; i <= filenum; i++) {
		if(_file_open[i].status==1){
		readfile(_file_open[i].address);
		}
	}
	readstring(_dic[0].en, "TEST");
	readstring(_dic[0].zh, "测试");
}



void drawbutton_1() {
	while (true) {
		if (_peekmessage(EX_MOUSE));
		BeginBatchDraw();
		if (button(gh / 2 - 100, 300, 200, 80, "点击开始")) {
			page = 2;
			break;
		}
		EndBatchDraw();
		msg_0();
	}
}
void drawbutton_2() {
	while (true) {
		if (_peekmessage(EX_MOUSE));
		BeginBatchDraw();
		if (button(20, 1.0/8*gw, gh-40, 80, "start")) {
			page = 1;
			break;
		}
		if (button(20, 1.0 / 8 * gw+200, gh - 40, 80, "word2")) {
			if(_file_open[2].status == 0){
				_file_open[2].status = 1;
			}
			else {
				_file_open[2].status = 0;
			}
		}
		if (button(20, 1.0 / 8 * gw + 300, gh - 40, 80, "word3")) {
			if (_file_open[3].status == 0) {
				_file_open[3].status = 1;
			}
			else {
				_file_open[3].status = 0;
			}
		}
		if (button(20, 1.0 / 8 * gw + 400, gh - 40, 80, "word4")) {
			if (_file_open[4].status == 0) {
				_file_open[4].status = 1;
			}
			else {
				_file_open[4].status = 0;
			}
		}
		if (button(20, 1.0 / 8 * gw + 100, gh - 40, 80, "word1")) {
			if (_file_open[1].status == 0) {
				_file_open[1].status = 1;
			}
			else {
				_file_open[1].status = 0;
			}
		}
		EndBatchDraw();
		msg_0();
	}
}
void page_0() {
	BeginBatchDraw();
	setbkcolor(GREEN);
	cleardevice();
	settextcolor(WHITE);
	settextstyle(48, 0, "微软雅黑");
	outtextxy(gh / 2 - textwidth("英语练习") / 2, 1.0 / 4.8 * gw, "英语练习");
	settextstyle(24, 0, "微软雅黑");
	outtextxy(20, gw-40, version);
	EndBatchDraw();
	drawbutton_1();
}
void page_1() {
	file_preparation();
	starttime = clock();
	pass_word_num = 0;
	wordindex = 0;
	score = 0;
	BeginBatchDraw();
	setbkcolor(GREEN);
	cleardevice();
	settextcolor(WHITE);
	EndBatchDraw();
	//------------------------开始循环-------------------------------//
	while (true) {
		//--------------------中止操作---------------------------------//
		if (score > nummax || (check_vkcode(VK_SHIFT)) || all_word_count == 0) {
			page = 2;
			break;
		}
		if (wordindex > all_word_count) {
			wordindex %= all_word_count;
		}
		BeginBatchDraw();
		cleardevice();
		setfillcolor(RGB(160, 160, 160));
		fillrectangle(50, 5.0 / 8 * gw - 15, gh - 50, 5.0 / 8 * gw + 60);
		settextstyle(48, 0, "微软雅黑");
		to_lower(_input_show, _input);
		outtextxy(gh / 2 - textwidth(_input_show) / 2, 5.0 / 8 * gw, _input_show);
		readstring(_output, _dic[wordindex].en);
		outtextxy(gh / 2 - textwidth(_output) / 2, 2.0 / 8 * gw, _output);
		readstring(_output, _dic[wordindex].zh);
		outtextxy(gh / 2 - textwidth(_output) / 2, 3.0 / 8 * gw, _output);
		settextstyle(24, 0, "微软雅黑");
		sprintf_s(show_text, sizeof(show_text), "Score : %d", score);
		outtextxy(20, 20, show_text);//-------------------------------------注意修改分数显示的位置-------------------//
		pasttime = clock() - starttime;
		sprintf_s(show_text, sizeof(show_text), "Time : %d", int(pasttime / 1000));
		outtextxy(gh - 20 - textwidth(show_text), 20, show_text);//-------------------------------------注意修改时间显示的位置-------------------//
		sprintf_s(show_text, sizeof(show_text), "Pass : %d", pass_word_num);
		outtextxy(20, 20 + textheight(show_text) + 10, show_text);//-------------------------------------注意修改通过数显示的位置-------------------//
		if (pasttime != 0) {
			sprintf_s(show_text, sizeof(show_text), "Average : %.2f", double(pass_word_num * 60000) / pasttime);
			outtextxy(gh - 20 - textwidth(show_text), 20 + textheight(show_text) + 10, show_text);
		}//-------------------------------------注意修改平均数显示的位置-------------------//
		EndBatchDraw();
		if(peekmessage(&msg,EX_KEY)) if (msg.message == WM_KEYDOWN) {
			if (msg.vkcode == VK_BACK) {
				if (wordnum > 0) {
					wordnum--;
					_input[wordnum] = UNDEFINE_ALTERNATE;
				}
			}
			else if (msg.vkcode >= 'A' && msg.vkcode <= 'Z') {
				if (wordnum < wordlimit) {
					_input[wordnum] = msg.vkcode;
					wordnum++;
				}
			}
			else if (msg.vkcode == VK_SPACE) {
				if (wordnum < wordlimit && wordnum>0) {
					_input[wordnum] = msg.vkcode;
					wordnum++;
				}
			}
			printf("key: %c word: ", msg.vkcode);
			for (int i = 0; i < wordnum; i++) {
				printf("%c", _input[i]);
			}
			printf("\n");
			substr(_input, 0, wordnum, wordcompare);
			readstring(dicprepare, _dic[wordindex].en);
			to_upper(dicprepare, dicprepare);
			substr(dicprepare, 0, strlen(_dic[wordindex].en), dicprepare);
			if (strcmp(wordcompare, _dic[wordindex].en) == 0) {
				score += 10;
				pass_word_num++;
				for (int i = 0; i < wordlimit; i++) _input[i] = UNDEFINE_ALTERNATE;
				wordnum = 0;
				wordindex += pasttime % (all_word_count * 5 + 1437);
				printf("现在索引数：%d\n", wordindex);
			}
			else if (strcmp(wordcompare, dicprepare) == 0) {
				score += 10;
				pass_word_num++;
				for (int i = 0; i < wordlimit; i++) _input[i] = UNDEFINE_ALTERNATE;
				wordnum = 0;
				wordindex += pasttime % (all_word_count * 5 + 1437);
				printf("现在索引数：%d\n", wordindex);
			}
		}
	}
}
	void page_2() {
		BeginBatchDraw();
		setbkcolor(GREEN);
		cleardevice();
		settextcolor(WHITE);
		EndBatchDraw();
		drawbutton_2();
	}
	int main() {
		initgraph(gh, gw, EX_SHOWCONSOLE);
		preparation();
		while (true) {
			switch (page)
			{
			case 0:
				printf("位于页面：%d\n", page);
				page_0();
				while (page == 0);
				break;
			case 1:
				printf("位于页面：%d\n", page);
				page_1();
				while (page == 1);
				break;
			case 2:
				printf("位于页面：%d\n", page);
				page_2();
				while (page == 2);
				break;
			default:
				return -1;
			}
		}
		return -1;
	}