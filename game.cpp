#include <iostream>
#include <conio.h>

#include "myconsole.h"
#include "mygraphics.h"

using namespace std;

void DrawPlayer(int x, int y, int& prevx, int& prevy, bool& redrawPlayer);

int main()
{
	int px = 200, py = 200;
	int prevx = px, prevy = py;
	bool redrawPlayer = true;
	
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 1;
	info.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
	//

	SetWindowLong(GetConsoleWindow(), GWL_STYLE, GetWindowLong(GetConsoleWindow(), GWL_STYLE) & ~WS_MAXIMIZEBOX & ~WS_SIZEBOX);
	myRect(0, 0, 2000, 2000, RGB(0, 0, 0), RGB(0, 0, 0));

	while (true)
	{
		DrawPlayer(px, py, prevx, prevy, redrawPlayer);

		int input = CheckKeyPressed();

		if (input == 87)
		{
			py -= 100;
			redrawPlayer = true;
		}
		else if (input == 83)
		{
			py += 100;
			redrawPlayer = true;
		}
	}

	Sleep(500);

	return 0;
}

void DrawPlayer(int x, int y, int& prevx, int& prevy, bool& redrawPlayer)
{
	if (redrawPlayer)
	{
		myRect(prevx, prevy - 30, prevx + 200, prevy + 30, RGB(0, 0, 0), RGB(0, 0, 0));
		myEllipse(prevx - 80, prevy - 80, prevx + 80, prevy + 80, RGB(0, 0, 0), RGB(0, 0, 0));

		myRect(x, y - 30, x + 200, y + 30, RGB(255, 255, 255), RGB(0, 0, 0));
		myEllipse(x - 80, y - 80, x + 80, y + 80, RGB(255, 255, 255), RGB(0, 0, 0));

		prevx = x;
		prevy = y;
		redrawPlayer = false;
	}
}