#include <iostream>
#include <conio.h>

#include "myconsole.h"
#include "mygraphics.h"

using namespace std;

// Global Variables
bool running = true;
int keyPress = 0;

/*
playerData[0]: The player’s current x position
playerData[1]: The player’s current y position
playerData[2]: The player’s previous x position
playerData[3]: The player’s previous y position
playerData[4]: If the player is to be redrawn (0 for no, 1 for yes)
playerData[5]: The current lane of the player (can be 0, 1 or 2)
playerData[6]: The number of lives the player has left
playerData[7]: The current type of powerup the player has (-1 means none)
playerData[8]: The current score
*/
int playerData[9] = {0, 0, 0, 0, 1, 1, 3, -1, 0};

/*
bulletList[0]: The bullet’s type (-1 means no bullet exists at this position)
bulletList[1]: The bullet’s current x position
bulletList[2]: The bullet’s current y position
bulletList[3]: The bullet’s previous x position
bulletList[4]: The bullet’s previous y position
bulletList[5]: If the bullet is to be redrawn (0 for no, 1 for yes)
bulletList[6]: The current lane of the bullet (can be 0, 1 or 2)
bulletList[7]: The move timer of the bullet
*/
int bulletList[20][8];

/*
entityList[0]: The entity’s type (-1 means no entity exists at this position, 0 means it’s a powerup, 1 and above are the different types of enemies)
entityList[1]: The entity’s current x position
entityList[2]: The entity’s current y position
entityList[3]: The entity’s previous x position
entityList[4]: The entity’s previous y position
entityList[5]: If the entity is to be redrawn (0 for no, 1 for yes)
entityList[6]: The current lane of the entity (can be 0, 1 or 2)
entityList[7]: The move timer of the entity
entityList[8]: The current hp of the entity
*/
int entityList[20][9];

// Initializing functions
void updatePlayer();
void drawPlayer();
void addBullet(int type);
void updateBullets();
void bulletCollisionCheck(int bulletIndex);
void drawBullet(int bulletIndex, bool isDestroying);
void deleteBullet(int bulletIndex);
void addEntity(int type, int lane);
void updateEntities();
void drawEntity(int entityIndex, bool isDestroying);
void deleteEntity(int entityIndex);
void entitySpawner();
void restartGame();

int main()
{
	// Initializing bullet and entity list
	for (int i = 0; i < 20; i++)
	{
		bulletList[i][0] = -1;
		entityList[i][0] = -1;
	}

	// Hiding cursor
	CONSOLE_CURSOR_INFO info;
	info.dwSize = 1;
	info.bVisible = FALSE;
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);

	// Maximizing window
	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
	Sleep(500);

	// Setting background
	myRect(0, 0, 2000, 2000, RGB(0, 0, 0), RGB(0, 0, 0));

	// Game loop
	while (running)
	{
		keyPress = CheckKeyPressed();
		if (keyPress == ESCKEY)
			running = false;

		//updatePlayer();
		//updateBullets();
		//updateEntities();

		Sleep(10);
	}

	return 0;
}