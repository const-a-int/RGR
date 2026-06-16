#pragma once

#include <iostream>
#include <string>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

void printShieldWithTitle();
void setup_windows_console();
int menu_choice(int min, int max);
void clear_cin();