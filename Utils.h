#define _CRT_SECURE_NO_WARNINGS
#pragma once
#include <string>
using namespace std;

class Utils
{
public:
    static void clearScreen();//清屏
    static bool isNumber(string str);// 判断字符串是不是纯数字
    static string getCurrentDate();// 获取当前日期
};
