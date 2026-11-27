#pragma once
#include <iostream>
#include <cstring>
#include <cstdlib>
using namespace std;

char* dupStr(const char* s)
{
    char* t = new char[strlen(s) + 1];
    strcpy_s(t, strlen(s) + 1, s);
    return t;
}