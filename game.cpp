/*
Cosmic Sentry

Members:
Muhammad Bin Zeeshan 26L-0565
Muhammad Umair 26L-0554
Wahab Ikram 26L-0644
*/

#include <iostream>
#include <conio.h>
#include <fstream>

#include "myconsole.h"
#include "mygraphics.h"

using namespace std;

// Global Variables
bool running = true;
int keyPress = 0;

const int bulletCountLimit = 20;
const int entityCountLimit = 20;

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
playerData[9]: The current highscore
*/
int playerData[10] = { 200, 0, 0, 0, 1, 1, 3, -1, 0, 0 };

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
int bulletList[bulletCountLimit][8];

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
int entityList[entityCountLimit][9];

/*This variable tells us what state the game is currently in :
0->at main menu
1->playing game
2->game over*/
int gameState = 0;

int selectedOption = 0;
bool menuDrawn = false;

COLORREF palette[2] = { RGB(0, 0, 0), RGB(255, 255, 255) };

RECT windowArea;
int middleLaneY;

char livesText[] = "Lives:";
char scoreText[] = "Score:";
char highscoreText[] = "Highscore:";
char powerupText[] = "Powerup:";

/*
entitySpawnerData[0]: spawn count
entitySpawnerData[1]: current spawn timer
entitySpawnerData[2]: minimum spawn time
entitySpawnerData[3]: maximum spawn time
entitySpawnerData[4]: speedy enemy chance
entitySpawnerData[5]: big enemy chance
entitySpawnerData[6]: current boss spawn timer
entitySpawnerData[7]: boss spawn time
*/
int entitySpawnerData[8] = {0, 20, 30, 60, 0, 0, 1000, 1000};

/*
bossData[0]: If the boss exists right now (0 for no, 1 for yes)
bossData[1]: The boss’s current x position
bossData[2]: The boss’s current y position
bossData[3]: The boss’s previous x position
bossData[4]: The boss’s previous y position
bossData[5]: If the boss is to be redrawn (0 for no, 1 for yes)
bossData[6]: The amount of hp the boss has left
bossData[7]: HP of shield
bossData[8]: spawns until shield goes up
bossData[9]: current enemy spawn time
bossData[10]: enemy spawn time
bossData[11]: current waves per spawn
bossData[12]: waves per spawn
bossData[13]: current delay per wave
bossData[14]: delay per wave
*/
int bossData[15] = {1, 0, 0, 0, 0, 1, 20, 0, 3, 90, 90, 3, 3, 0, 12};

const int numCharArrayLimit = 10;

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
void restartGame(bool ishardcore = false);
void displayMainMenu(int & selectedOption, bool & menuDrwan);
void displayGameOver(int& selectedOption, bool& menuDrawn);
int loadHighscore();
void saveHighscore();
void updateBossfight();
void drawBossfight(bool isDestroying);
int clamp(int value, int min, int max);
void convertIntToCharArray(char charArray[numCharArrayLimit], int number);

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

	// Maximizing windo
	
	ShowWindow(GetConsoleWindow(), SW_MAXIMIZE);
	Sleep(500);

	// Setting background
	myRect(0, 0, 2000, 2000, RGB(0, 0, 0), RGB(0, 0, 0));

	// Get window bounds and initialize player y
	GetClientRect(GetConsoleWindow(), &windowArea);
	middleLaneY = windowArea.bottom / 2;
	playerData[1] = middleLaneY;
	playerData[9] = loadHighscore();
	
	int gameOverSelectedOption = 0;
	bool gameOverDrawn = false;
	int prevGameState = 0;
	
	// Game loop
	while (running)
	{
		keyPress = CheckKeyPressed();
		if (keyPress == ESCKEY)
			running = false;

		if (gameState == 0)
		{
			if (prevGameState != 0)
			{
				selectedOption = 0;
				menuDrawn = false;
			}
			displayMainMenu(selectedOption, menuDrawn);
		}
		if (gameState == 1)
		{
			if (keyPress == 'M')
			{
				// for going back to the menue when palyer press M
				gameState = 0;       
				menuDrawn = false;   
			}
			else
			{
				updatePlayer();
				updateEntities();
				updateBullets();
				entitySpawner();
				if (bossData[0] == 1)
					updateBossfight();
			}
		}
		if (gameState == 2)
		{
			if (prevGameState != 2)
			{
				gameOverSelectedOption = 0;
				gameOverDrawn = false;
			}
			displayGameOver(gameOverSelectedOption, gameOverDrawn);
		}
		
		prevGameState = gameState;
		
		Sleep(5);
	}

	return 0;
}

void updatePlayer()
{
	if (gameState != 1)
		return;

	if (keyPress == UPKEY && playerData[1] > middleLaneY - 250)
	{
		playerData[1] -= 250;
		playerData[4] = 1;
		playerData[5]--;
	}
	else if (keyPress == DOWNKEY && playerData[1] < middleLaneY + 250)
	{
		playerData[1] += 250;
		playerData[4] = 1;
		playerData[5]++;
	}
	else if (keyPress == 'Z')
	{
		addBullet(0);
	}
	else if (keyPress == 'X' && playerData[7] != -1)
	{
		addBullet(playerData[7] + 1);
		playerData[7] = -1;
	}

	drawPlayer();
}

void drawPlayer()
{
	if (playerData[4] == 1)
	{
		int r = 80; 
		// Erase previous position
		myRect(playerData[2], playerData[3] - 40, playerData[2] + 120, playerData[3] + 40, palette[0], palette[0]);
		myEllipse(playerData[2] - r, playerData[3] - r, playerData[2] + r, playerData[3] + r, palette[0], palette[0]);

		myRect(-5, middleLaneY + 450, 2000, 2000, palette[0], palette[0]);

		// Draw at new position
		myRect(playerData[0], playerData[1] - 40, playerData[0] + 120, playerData[1] + 40, palette[1], palette[0]);
		myEllipse(playerData[0] - r, playerData[1] - r, playerData[0] + r, playerData[1] + r, palette[1], palette[0]);

		// Draw space station
		myRect(-5, middleLaneY - 350, 200, middleLaneY + 350, palette[1], palette[0]);
		myLine(-5, middleLaneY - 400, 200, middleLaneY - 350, palette[1]);
		myLine(-5, middleLaneY + 400, 200, middleLaneY + 350, palette[1]);

		myRect(200, middleLaneY - 132, 2000, middleLaneY - 128, palette[1], palette[1]);
		myRect(200, middleLaneY + 128, 2000, middleLaneY + 132, palette[1], palette[1]);

		// Draw UI at the bottom
		myLine(-5, middleLaneY + 450, 2000, middleLaneY + 450, palette[1]);

		int livesX = 50, livesY = middleLaneY + 490;
		myDrawText(50, middleLaneY + 490, 20, livesText, palette[1], palette[0]);
		livesX += 70;
		livesY += 10;
		myRect(livesX - 20, livesY - 20, livesX + 20, livesY + 20, palette[1], palette[1]);
		if (playerData[6] >= 2)
		{
			livesX += 50;
			myRect(livesX - 20, livesY - 20, livesX + 20, livesY + 20, palette[1], palette[1]);
		}
		if (playerData[6] >= 3)
		{
			livesX += 50;
			myRect(livesX - 20, livesY - 20, livesX + 20, livesY + 20, palette[1], palette[1]);
		}

		myRect(300, middleLaneY + 520, 420, middleLaneY + 640, palette[1], palette[0]);
		myDrawText(330, middleLaneY + 480, 20, powerupText, palette[1], palette[0]);

		if (playerData[7] != -1)
		{
			myEllipse(330, middleLaneY + 550, 390, middleLaneY + 610, palette[1], palette[1]);
		}

		myDrawText(50, middleLaneY + 550, 20, scoreText, palette[1], palette[0]);
		myDrawText(50, middleLaneY + 600, 20, highscoreText, palette[1], palette[0]);

		char scoreCharArray[numCharArrayLimit];
		char highscoreCharArray[numCharArrayLimit];
		for (int i = 0; i < numCharArrayLimit; i++)
		{
			scoreCharArray[i] = '\0';
			highscoreCharArray[i] = '\0';
		}

		convertIntToCharArray(scoreCharArray, playerData[8]);
		convertIntToCharArray(highscoreCharArray, playerData[9]);

		myDrawText(150, middleLaneY + 550, 20, scoreCharArray, palette[1], palette[0]);
		myDrawText(150, middleLaneY + 600, 20, highscoreCharArray, palette[1], palette[0]);

		// Setting prev x and y to current x and y
		playerData[2] = playerData[0];
		playerData[3] = playerData[1];
		playerData[4] = 0;
	}
}

void addBullet(int type)
{
	// Finding  the first empty row in bulletList
	for (int i = 0; i < bulletCountLimit; i++)
	{
		if (bulletList[i][0] == -1)
		{
			bulletList[i][0] = type;                   // bullet type
			bulletList[i][1] = playerData[0] + 130;
			bulletList[i][2] = playerData[1];
			bulletList[i][3] = bulletList[i][1];
			bulletList[i][4] = bulletList[i][2];
			bulletList[i][5] = 1;
			bulletList[i][6] = playerData[5];
			bulletList[i][7] = 0;                      // move timer

			if (type == 1)
			{
				bulletList[i][7] = 5;
				bulletCollisionCheck(i);
				drawBullet(i, false);
			}

			break; // bullet added, stop searching
		}
	}
}

void bulletCollisionCheck(int bulletIndex)
{
	for (int i = 0; i < entityCountLimit; i++)
	{
		// Check if entity exists and is in the same lane
		if (entityList[i][0] != -1 && entityList[i][6] == bulletList[bulletIndex][6])
		{
			// Collision check

			if (bulletList[bulletIndex][0] != 1)
			{
				int bulletX = bulletList[bulletIndex][1];
				int entityX = entityList[i][1];
				if (entityX - bulletX < 40)
				{
					if (entityList[i][0] != 0)
					{
						playerData[8] += 50;

						if (playerData[8] > playerData[9])
							playerData[9] = playerData[8];

						playerData[4] = 1;
					}

					entityList[i][8]--;

					if (entityList[i][8] <= 0)
					{
						deleteEntity(i);
					}
					deleteBullet(bulletIndex);
				}
			}
			else
			{
				entityList[i][8]--;
				if (entityList[i][8] <= 0)
				{
					deleteEntity(i);
				}
			}
		}
	}

	if (bulletList[bulletIndex][0] != -1 && bossData[0] == 1)
	{
		int bulletX = bulletList[bulletIndex][1];

		if (bossData[1] - bulletX < 40)
		{
			static int lastHitFrame = 0;
			static int currentFrame = 0;
			currentFrame++;
			
			if (currentFrame != lastHitFrame)
			{
				lastHitFrame = currentFrame;
				bossData[5] = 1;
				bossData[6]--;
				if (bossData[6] <= 0)
				{
					drawBossfight(true);
					bossData[0] = 0;
					entitySpawnerData[6] = entitySpawnerData[7];
					playerData[4] = 1;
				}
			}
		}
	}
}

void updateBullets()
{
	if (gameState != 1)
		return;

	for (int i = 0; i < bulletCountLimit; i++)
	{
		// work only if the bullet exist 
		if (bulletList[i][0] != -1)
		{
			// when move timer reached zero then bullet goes to right
			if (bulletList[i][7] <= 0)
			{
				bulletList[i][7] = 1;      // reset timer
				if (bulletList[i][0] != 1)
				{
					bulletList[i][1] += 30;
					bulletList[i][5] = 1; // needs redraw
				}
				else
					deleteBullet(i);

				// Bullet went off-screen
				if (bulletList[i][1] > windowArea.right)
				{
					deleteBullet(i);
				}
			}
			else
				bulletList[i][7]--;        // decrease move timer

			drawBullet(i, false);
			bulletCollisionCheck(i);
		}
	}
}
void drawBullet(int bulletIndex, bool isDestroying)
{
	int type = bulletList[bulletIndex][0];
	int x = bulletList[bulletIndex][1];
	int y = bulletList[bulletIndex][2];
	int prevX = bulletList[bulletIndex][3];
	int prevY = bulletList[bulletIndex][4];

	if (bulletList[bulletIndex][5] == 1)
	{
		if (type == 0)
			myRect(prevX, prevY - 4, prevX + 40, prevY + 4, palette[0], palette[0]);
		else if (type == 1)
			myRect(prevX, prevY - 10, prevX + 2000, prevY + 10, palette[0], palette[0]);

		if (isDestroying == false)
		{
			if (type == 0)
				myRect(x, y - 4, x + 40, y + 4, palette[1], palette[1]);
			else if (type == 1)
				myRect(x, y - 10, x + 2000, y + 10, RGB(255, 210, 0), RGB(255, 200, 0));
			else
				myEllipse(x, y - 15, x + 50, y + 15, RGB(0, 205, 255), RGB(0, 200, 255));
		}


		bulletList[bulletIndex][3] = x;
		bulletList[bulletIndex][4] = y;
		bulletList[bulletIndex][5] = 0;
	}
}
void deleteBullet(int bulletIndex)
{
	bulletList[bulletIndex][5] = 1;
	drawBullet(bulletIndex, true);
	bulletList[bulletIndex][0] = -1;
}
void addEntity(int type, int lane)
{
	// Keep lane between 0 and 2
	if (lane < 0) lane = 0;
	if (lane > 2) lane = 2;


	for (int i = 0; i < entityCountLimit; i++)
	{
		if (entityList[i][0] == -1)
		{
			entityList[i][0] = type;
			entityList[i][1] = windowArea.right;
			entityList[i][2] = middleLaneY + (lane - 1) * 250;
			entityList[i][3] = entityList[i][1];
			entityList[i][4] = entityList[i][2];
			entityList[i][5] = 1;
			entityList[i][6] = lane;
			entityList[i][7] = 0;


			if (type == 3)
				entityList[i][8] = 2;
			else
				entityList[i][8] = 1;

			break;
		}
	}
}
void drawEntity(int entityIndex, bool isDestroying)
{
	int type = entityList[entityIndex][0];
	int x = entityList[entityIndex][1];
	int y = entityList[entityIndex][2];
	int prevX = entityList[entityIndex][3];
	int prevY = entityList[entityIndex][4];


	if (entityList[entityIndex][5] == 1 || isDestroying || x != prevX || y != prevY)
	{
		// Erase at the previous position
		int left = prevX;
		if (left < 205)
			left = 205;
		myRect(left, prevY - 45, prevX + 85, prevY + 45, palette[0], palette[0]);

		// Draw at the new position.
		if (isDestroying == false && type != -1 && x >= 205)
		{
			if (type == 0)
				myEllipse(x, y - 25, x + 50, y + 25, RGB(0, 255, 0), RGB(0, 150, 0));
			else if (type == 1)
				myRect(x, y - 30, x + 60, y + 30, RGB(255, 0, 0), RGB(150, 0, 0));
			else if (type == 2)
				myEllipse(x, y - 35, x + 70, y + 35, RGB(255, 140, 0), RGB(200, 90, 0));
			else
				myRect(x, y - 40, x + 80, y + 40, RGB(180, 0, 255), RGB(100, 0, 150));
		}


		entityList[entityIndex][3] = x;
		entityList[entityIndex][4] = y;
		entityList[entityIndex][5] = 0;
	}
}
void updateEntities()
{
	if (gameState != 1)
		return;

	for (int i = 0; i < entityCountLimit; i++)
	{
		// Check if entity exists
		if (entityList[i][0] != -1)
		{
			// Move timer check
			if (entityList[i][7] <= 0)
			{
				// Move entity
				entityList[i][1] -= 50;

				// Damage player if entity has reached spaceship, else reset move timer
				if (entityList[i][1] <= 150)
				{
					if (entityList[i][0] == 0)
					{
						playerData[7] = 0;//rand() % 2;
						playerData[4] = 1;
					}
					else
					{
						playerData[6]--;
						playerData[4] = 1;
						if (playerData[6] <= 0)
						{
							if (playerData[6] <= 0){
								gameState = 2;              
								saveHighscore();
								myRect(0, 0, 2000, 2000, palette[0], palette[0]);
								return;
							}
							//restartGame(false);
						}
					}
					// Destroy entity and perform action according to if the entity was a powerup or enemy
					entityList[i][0] = -1;
				}
				else
				{
					if (entityList[i][0] == 2)
						entityList[i][7] = 3;
					else
						entityList[i][7] = 6;
				}
			}
			else
				entityList[i][7]--;

			drawEntity(i, entityList[i][0] == -1);
		}
	}
}
void deleteEntity(int entityIndex)
{
	entityList[entityIndex][5] = 1;     // make sure it gets erased
	drawEntity(entityIndex, true);      // erase it from the screen
	entityList[entityIndex][0] = -1;    // entity no longer exists
}

void restartGame(bool isHardcore)
{
	ClearScreen();
	myRect(0, 0, 2000, 2000, palette[0], palette[0]);

	playerData[0] = 200;
	playerData[1] = middleLaneY;
	playerData[2] = 0;
	playerData[3] = 0;
	playerData[4] = 1;
	playerData[5] = 1;
	if (isHardcore)
		playerData[6] = 1;
	else
		playerData[6] = 3;
	playerData[7] = -1;
	playerData[8] = 0;

	for (int i = 0; i < bulletCountLimit; i++)
	{
		bulletList[i][0] = -1;
	}

	for (int i = 0; i < entityCountLimit; i++)
	{
		entityList[i][0] = -1;
	}

	gameState = 1;
}

void displayMainMenu(int& selectedOption, bool& menuDrawn)
{
	if (!menuDrawn)
	{
		myRect(0, 0, 2000, 2000, RGB(0, 0, 0), RGB(0, 0, 0));

		char title[] = "COSMIC SENTRY";
		myDrawTextWithFont(windowArea.right / 2 - 200, middleLaneY - 200, 60, title, RGB(255, 255, 255), RGB(0, 0, 0));

		char options[3][50] = { "PLAY", "HARDCORE", "EXIT" };
		int optionCount = 3;

		for (int i = 0; i < optionCount; i++)
		{
			int y = middleLaneY + i * 80;
			COLORREF textColor = (i == selectedOption) ? RGB(255, 210, 0) : RGB(200, 200, 200);
			myDrawTextWithFont(windowArea.right / 2 - 100, y, 30, options[i], textColor, RGB(0, 0, 0));
		}

		char hint[] = "UP/DOWN to navigate, ENTER to select";
		myDrawText(windowArea.right / 2 - 150, middleLaneY + 280, 20, hint, RGB(150, 150, 150), RGB(0, 0, 0));

		menuDrawn = true;
	}

	if (keyPress == UPKEY && selectedOption > 0)
	{
		selectedOption--;
		menuDrawn = false;
	}
	else if (keyPress == DOWNKEY && selectedOption < 2)
	{
		selectedOption++;
		menuDrawn = false;
	}
	else if (keyPress == 13) // 13 is the ASCII  of ENTER  key
	{
		if (selectedOption == 0)
		{
			restartGame(false);
			menuDrawn = false;
		}
		else if (selectedOption == 1)
		{
			restartGame(true);
			menuDrawn = false;
		}
		else if (selectedOption == 2)
		{
			running = false;
		}
		keyPress = 0;
	}
}

int loadHighscore()
{
	ifstream fin("highscore.txt");

	if (!fin)
	{
		return 0;
	}
	else
	{
		int highscore;
		fin >> highscore;
		fin.close();
		return highscore;
	}
}

void saveHighscore()
{
	ofstream outFile("highscore.txt");

	if (!outFile)
	{
		cerr<< "Error opening file for writing!"<<endl;
	}
	else
	{
		outFile << playerData[9];
		outFile.close();
	}
}

void entitySpawner()
{
	if (bossData[0] == 0)
	{
		if (entitySpawnerData[1] == 0)
		{
			int type = 1;
			int roll = rand() % 100;


			if (roll < 10)
			{
				type = 0;
			}
			else
			{
				if (roll < entitySpawnerData[4])
					type = 2;
				else if (roll < entitySpawnerData[5] + entitySpawnerData[4])
					type = 3;
			}

			addEntity(type, rand() % 3);
			entitySpawnerData[0]++;
			entitySpawnerData[1] = entitySpawnerData[2] + (rand() % (entitySpawnerData[3] - entitySpawnerData[2]));

			if (entitySpawnerData[0] % 3 == 0)
			{
				entitySpawnerData[2] = clamp(entitySpawnerData[2] - 4, 12, 999);
				entitySpawnerData[3] = clamp(entitySpawnerData[3] - 7, 40, 999);
			}
			if (entitySpawnerData[0] % 5 == 0)
			{
				entitySpawnerData[4] = clamp(entitySpawnerData[4] + 10, 0, 30);
			}
			if (entitySpawnerData[0] % 6 == 0)
			{
				entitySpawnerData[5] = clamp(entitySpawnerData[5] + 8, 0, 30);
			}
		}
		else
		{
			entitySpawnerData[1]--;
		}

		if (entitySpawnerData[6] <= 0)
		{
			bossData[0] = 1;
			bossData[1] = windowArea.right;
			bossData[2] = middleLaneY;
			bossData[3] = bossData[1];
			bossData[4] = bossData[2];
			bossData[5] = 1;

			bossData[6] = bossData[7];
			bossData[8] = 3;
			bossData[9] = bossData[10];
			bossData[11] = bossData[12];
			bossData[13] = bossData[14];
		}
		else
		{
			//entitySpawnerData[6]--;
		}
	}
}

int clamp(int value, int min, int max)
{
	if (value > max)
		return max;
	else if (value < min)
		return min;
	else
		return value;
}

void updateBossfight()
{
	if (bossData[9] <= 0)
	{
		if (bossData[11] > 0)
		{
			if (bossData[13] <= 0)
			{
				addEntity(rand() % 3 + 1, 0);
				addEntity(rand() % 3 + 1, 1);
				addEntity(rand() % 3 + 1, 2);
				bossData[13] = bossData[14];
				bossData[11]--;
			}
			else
			{
				bossData[13]--;
			}
		}
		else
		{
			bossData[8]--;
			bossData[9] = bossData[10];
			bossData[11] = bossData[12];

			if (bossData[8] <= 0)
			{
				bossData[7] = 5;
				bossData[8] = 3;
			}
		}
	}
	else
	{
		bossData[9]--;
	}

	if (bossData[1] > 400)
	{
		bossData[1] -= 2;
		bossData[5] = 1;
	}

	drawBossfight(false);
}

void convertIntToCharArray(char charArray[numCharArrayLimit], int number)
{
	char reverseOrderArray[numCharArrayLimit];
	int numberLength = 0;

	if (number == 0)
	{
		reverseOrderArray[0] = 48;
		numberLength = 1;
	}
	while (number != 0)
	{
		int digit = number % 10;
		number /= 10;
		reverseOrderArray[numberLength] = 48 + digit;
		numberLength++;
	}

	for (int i = numberLength - 1; i >= 0; i--)
	{
		charArray[numberLength - 1 - i] = reverseOrderArray[i];
	}
}

void drawBossfight(bool isDestroying)
{
    if (bossData[0] != 1)
        return;

    int x = bossData[1];
    int y = bossData[2];
    int prevX = bossData[3];
    int prevY = bossData[4];

    if (bossData[5] == 1 || isDestroying || x != prevX || y != prevY)
    {
        myRect(prevX - 50, prevY - 100, prevX + 150, prevY + 80, palette[0], palette[0]);

        if (isDestroying == false && x >= 205)
        {
            myRect(x - 40, y - 70, x + 140, y + 70, palette[1], palette[0]);
            
            myEllipse(x - 20, y - 50, x + 120, y + 50, RGB(255, 0, 0), RGB(150, 0, 0));
            
            if (bossData[7] > 0)
            {
                myEllipse(x - 50, y - 80, x + 150, y + 80, RGB(0, 200, 255), RGB(0, 0, 0));
            }
            
            myRect(x - 40, y - 90, x + 140, y - 80, palette[1], palette[1]);
            
             int hpWidth = 180 * bossData[6] / 20;
            myRect(x - 40, y - 90, x - 40 + hpWidth, y - 80, RGB(0, 255, 0), RGB(0, 255, 0));
        }
        bossData[3] = x;
        bossData[4] = y;
        bossData[5] = 0;  
    }
}
void displayGameOver(int& selectedOption, bool& drawn)
{
	char scoreText[] = " Score:";
	char highScoreText[] = "High Score:";
	char scoreCharArray[numCharArrayLimit];
	char highscoreCharArray[numCharArrayLimit];
	for (int i = 0; i < numCharArrayLimit; i++)
	{
		scoreCharArray[i] = '\0';
		highscoreCharArray[i] = '\0';
	}
	
	convertIntToCharArray(scoreCharArray, playerData[8]);
	convertIntToCharArray(highscoreCharArray, playerData[9]);

	char gameOverText[] = "GAME OVER!";
	
	if (!drawn)
	{
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY - 100, 60, gameOverText, RGB(255, 50, 50), RGB(0, 0, 0));
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY, 30, scoreText, RGB(255, 210, 0), RGB(0, 0, 0));
		myDrawTextWithFont(windowArea.right / 2 - 40, middleLaneY, 30, scoreCharArray, RGB(255, 210, 0), RGB(0, 0, 0));
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 80, 30, highScoreText, RGB(0, 255, 100), RGB(0, 0, 0));
		myDrawTextWithFont(windowArea.right / 2 + 10, middleLaneY + 80, 30, highscoreCharArray, RGB(0, 255, 100), RGB(0, 0, 0));

		char options[3][50] = { "RESTART", "MAIN MENU", "EXIT" };
		int optionCount = 3;

		for (int i = 0; i < optionCount; i++)
		{
			int y = middleLaneY + 180 + i * 60;
			COLORREF textColor = (i == selectedOption) ? RGB(255, 210, 0) : RGB(200, 200, 200);
			myDrawTextWithFont(windowArea.right / 2 - 100, y, 40, options[i], textColor, RGB(0, 0, 0));
		}

		char hint[] = "ENTER to retry, ESC for menu";
		myDrawText(windowArea.right / 2 - 50, middleLaneY + 800, 20, hint, RGB(150, 150, 150), RGB(0, 0, 0));

		drawn = true;
	}


	if (keyPress == UPKEY && selectedOption > 0)
	{
		selectedOption--;
		drawn = false;
	}
	else if (keyPress == DOWNKEY && selectedOption < 2)
	{
		selectedOption++;
		drawn = false;
	}
	else if (keyPress == 13) // 13 is the ASCII  of ENTER  key
	{
		if (selectedOption == 0)
		{
			restartGame(false);
			drawn = false;
		}
		else if (selectedOption == 1)
		{
			gameState = 0;
			drawn = false;
		}
		else if (selectedOption == 2)
		{
			running = false;
		}
		keyPress = 0;
	}
	else if (keyPress == ESCKEY) {
		gameState = 0;
		drawn = false;
		keyPress = 0;
	}
}