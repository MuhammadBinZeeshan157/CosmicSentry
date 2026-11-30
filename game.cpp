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
bool paused = false;
bool inHardcore = false;

const int bulletCountLimit = 40;
const int entityCountLimit = 25;
const int numCharArrayLimit = 10;

int selectedOption = 0;
bool menuDrawn = false;

RECT windowArea;
int middleLaneY;
const int playerNameLimit = 16;  // just 15 character and space 
char playerName[playerNameLimit] = "Player";
char playerLabelText[] = "Player:";

char livesText[] = "Lives:";
char scoreText[] = "Score:";
char highscoreText[] = "Highscore:";
char powerupText[] = "Powerup:";
char laserPowerupText[] = "Piercing Laser";
char turretPowerupText[] = "Auto Turret";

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
2->game over
3->controls screen*/
int gameState = 0;

/*
palette[0] = Black
palette[1] = White
palette[2] = Background color
palette[3] = Player outline
palette[4] = Player fill
palette[5] = Enemy outline
palette[6] = Enemy fill
palette[7] = Powerup outline
palette[8] = Powerup fill
palette[9] = Bullet color
palette[10] = Laser color
palette[11] = Boss outline
palette[12] = Boss fill
*/
COLORREF palette[13] = { RGB(0, 0, 0), RGB(255, 255, 255), RGB(30, 8, 50), RGB(0, 255, 115), RGB(0, 115, 45), RGB(255, 35, 0), RGB(115, 5, 0), RGB(0, 115, 255), RGB(0, 45, 115), RGB(70, 255, 200), RGB(255, 180, 0), RGB(255, 140, 0), RGB(115, 65, 0)};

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
int entitySpawnerData[8] = {0, 20, 30, 60, 0, 0, 800, 800};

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
bossData[15]: wave in which random powerup should spawn
bossData[16]: Lane in which random powerup should spawn
bossData[17]: Has powerup info been set for this spawn (0 = false, 1 = true)
*/
int bossData[18] = {0, 0, 0, 0, 0, 1, 20, 0, 2, 95, 95, 3, 3, 0, 25, -1, -1, 0};

/*
turretPowerupData[0]: current shoot timer
turretPowerupData[1]: shoot time
turretPowerupData[2]: life timer
*/
int turretPowerupData[3][3];

// Initializing functions
void updatePlayer();														// Muhammad Bin Zeeshan
void drawPlayer();															// Muhammad Bin Zeeshan
void drawTurretPowerup(int lane, bool isDestroying);						// Muhammad Bin Zeeshan
void addBullet(int type, int turretLane = -1);								// Muhammad Umair
void updateBullets();														// Muhammad Umair
void bulletCollisionCheck(int bulletIndex);									// Muhammad Bin Zeeshan
void drawBullet(int bulletIndex, bool isDestroying);						// Muhammad Umair
void deleteBullet(int bulletIndex);											// Muhammad Umair
void addEntity(int type, int lane, int spawnX = -1);						// Muhammad Umair
void updateEntities();														// Muhammad Bin Zeeshan
void drawEntity(int entityIndex, bool isDestroying);						// Muhammad Umair
void deleteEntity(int entityIndex);											// Muhammad Umair
void entitySpawner();														// Muhammad Bin Zeeshan
void restartGame(bool ishardcore = false);									// Wahab Ikram
void displayMainMenu(int & selectedOption, bool & menuDrwan);				// Wahab Ikram
void displayGameOver(int& selectedOption, bool& menuDrawn);					// Wahab Ikram
int loadHighscore();														// Muhammad Bin Zeeshan
void saveHighscore();														// Wahab Ikram
void updateBossfight();														// Muhammad Bin Zeeshan
void drawBossfight(bool isDestroying);										// Wahab Ikram
int clamp(int value, int min, int max);										// Muhammad Bin Zeeshan
void convertIntToCharArray(char charArray[numCharArrayLimit], int number);	// Muhammad Bin Zeeshan
void askPlayerName();                                                       // Muhammad Umair
void playWinSound();                                                        // Muhammad Umair
void playLoseSound();                                                       // Muhammad Umair
void displayControls(bool& menuDrawn);										// Muhammad Bin Zeeshan

// Plays a sound when starting the game
void playWinSound()
{
 Beep(523, 200);
 Beep(659, 200);
 Beep(784, 200);
 Beep(1047, 500);
}

// Plays a sound when the player loses
void playLoseSound()
{
 Beep(466, 350); 
Beep(440, 350);
Beep(415, 350);
Beep(392, 900); 
}

// Initializes the game and contains the game loop
int main()
{
	// Initializing bullet and entity list
	for (int i = 0; i < bulletCountLimit; i++)
	{
		bulletList[i][0] = -1;
	}

	for (int i = 0; i < entityCountLimit; i++)
	{
		entityList[i][0] = -1;
	}

	for (int i = 0; i < 3; i++)
	{
		turretPowerupData[i][0] = 0;
		turretPowerupData[i][1] = 30;
		turretPowerupData[i][2] = 0;
	}
	//before the name game strat to ask palyer name
    askPlayerName();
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
			paused = false;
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
				if (keyPress == 'P')
					paused = !paused;
				if (!paused)
				{
					updatePlayer();
					updateEntities();
					updateBullets();
					entitySpawner();
					if (bossData[0] == 1)
						updateBossfight();
				}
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
		if (gameState == 3)
		{
			if (prevGameState != 3)
			{
				menuDrawn = false;
			}
			displayControls(menuDrawn);
		}
		
		prevGameState = gameState;
		
		Sleep(5);
	}

	return 0;
}

// Updates the player according to key presses. Handles movement and shooting. Calls drawPlayer at the end
void updatePlayer()
{
	if (gameState != 1)
		return;

	if (keyPress == UPKEY && playerData[1] > middleLaneY - 250)
	{
		playerData[1] -= 250;
		playerData[4] = 1;
		playerData[5]--;
		bossData[5] = 1;
	}
	else if (keyPress == DOWNKEY && playerData[1] < middleLaneY + 250)
	{
		playerData[1] += 250;
		playerData[4] = 1;
		playerData[5]++;
		bossData[5] = 1;
	}
	else if (keyPress == 'Z')
	{
		addBullet(0);
	}
	else if (keyPress == 'X' && playerData[7] != -1)
	{
		if (playerData[7] == 1 && turretPowerupData[playerData[5]][2] <= 0)
		{
			turretPowerupData[playerData[5]][0] = turretPowerupData[playerData[5]][1];
			turretPowerupData[playerData[5]][2] = 250;
			playerData[7] = -1;
			playerData[4] = 1;
			bossData[5] = 1;
		}
		else
		{
			addBullet(playerData[7] + 1);
			playerData[7] = -1;
			playerData[4] = 1;
			bossData[5] = 1;
		}
	}

	for (int i = 0; i < 3; i++)
	{
		if (turretPowerupData[i][2] > 0)
		{
			if (turretPowerupData[i][0] <= 0)
			{
				addBullet(0, i);
				turretPowerupData[i][0] = turretPowerupData[i][1];
			}
			else
			{
				turretPowerupData[i][0]--;
			}
			turretPowerupData[i][2]--;
			if (turretPowerupData[i][2] == 0)
				drawTurretPowerup(i, true);
		}
	}

	drawPlayer();
}

// Renders the player, spaceship and bottom UI
void drawPlayer()
{
	if (playerData[4] == 1)
	{
		int r = 80;
		// Erase previous position
		myRect(playerData[2], playerData[3] - 40, playerData[2] + 120, playerData[3] + 40, palette[2], palette[2]);
		myEllipse(playerData[2] - r, playerData[3] - r, playerData[2] + r, playerData[3] + r, palette[2], palette[2]);

		myRect(-5, middleLaneY + 450, 2000, 2000, palette[0], palette[0]);

		// Draw at new position
		myRect(playerData[0], playerData[1] - 40, playerData[0] + 120, playerData[1] + 40, palette[3], palette[4]);
		myEllipse(playerData[0] - r, playerData[1] - r, playerData[0] + r, playerData[1] + r, palette[3], palette[4]);

		// Draw space station
		myRect(-5, middleLaneY - 350, 200, middleLaneY + 350, palette[3], palette[4]);
		myLine(-5, middleLaneY - 400, 200, middleLaneY - 350, palette[3]);
		myLine(-5, middleLaneY + 400, 200, middleLaneY + 350, palette[3]);

		myRect(200, middleLaneY - 132, 2000, middleLaneY - 128, palette[3], palette[3]);
		myRect(200, middleLaneY + 128, 2000, middleLaneY + 132, palette[3], palette[3]);

		// Draw UI at the bottom
		myLine(-5, middleLaneY + 450, 2000, middleLaneY + 450, palette[1]);
		  // Player name at top
		myDrawText(20, middleLaneY - 330, 20, playerLabelText, palette[1], palette[4]);
        myDrawText(20, middleLaneY - 300, 20, playerName, palette[1], palette[4]);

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

		// Powerup display
		myRect(310, middleLaneY + 510, 410, middleLaneY + 610, palette[1], palette[0]);
		myDrawText(330, middleLaneY + 480, 20, powerupText, palette[1], palette[0]);

		if (playerData[7] == 0)
		{
			myRect(320, middleLaneY + 550, 400, middleLaneY + 570, palette[1], palette[1]);
			myDrawText(310, middleLaneY + 630, 20, laserPowerupText, palette[1], palette[0]);
		}
		else if (playerData[7] == 1)
		{
			myRect(330, middleLaneY + 545, 370, middleLaneY + 575, palette[1], palette[0]);
			myRect(370, middleLaneY + 550, 385, middleLaneY + 570, palette[1], palette[0]);
			myDrawText(315, middleLaneY + 630, 20, turretPowerupText, palette[1], palette[0]);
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

		if (turretPowerupData[0][2] > 0)
			drawTurretPowerup(0, false);
		if (turretPowerupData[1][2] > 0)
			drawTurretPowerup(1, false);
		if (turretPowerupData[2][2] > 0)
			drawTurretPowerup(2, false);

		// Setting prev x and y to current x and y
		playerData[2] = playerData[0];
		playerData[3] = playerData[1];
		playerData[4] = 0;
	}
}

// Draws the extra turret powerup when placed
void drawTurretPowerup(int lane, bool isDestroying)
{
	int turretY = middleLaneY + (-250 + (250 * lane));

	if (isDestroying)
	{
		myRect(370, turretY - 40, 450, turretY + 40, palette[2], palette[2]);
		myRect(450, turretY - 15, 480, turretY + 15, palette[2], palette[2]);
	}
	else
	{
		myRect(370, turretY - 40, 450, turretY + 40, palette[3], palette[4]);
		myRect(450, turretY - 15, 480, turretY + 15, palette[3], palette[4]);
	}
}

// Adds a bullet into the list of bullets and initializes all values
void addBullet(int type, int turretLane)
{
	// Finding  the first empty row in bulletList
	for (int i = 0; i < bulletCountLimit; i++)
	{
		if (bulletList[i][0] == -1)
		{
			bulletList[i][0] = type;                   // bullet type
			if (turretLane == -1)
			{
				bulletList[i][1] = playerData[0] + 130;
				bulletList[i][2] = playerData[1];
			}
			else
			{
				bulletList[i][1] = playerData[0] + 230;
				bulletList[i][2] = middleLaneY + (-250 + (250 * turretLane));
			}
			bulletList[i][3] = bulletList[i][1];
			bulletList[i][4] = bulletList[i][2];
			bulletList[i][5] = 1;
			bulletList[i][6] = turretLane == -1 ? playerData[5] : turretLane;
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

// Checks if a bullet is colliding with any kind of entity (including the boss)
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
						playerData[8] += 10;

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
		int bossX = bossData[7] > 0 ? bossData[1] - 100 : bossData[1];

		if (bossX - bulletX < 40)
		{
			bossData[5] = 1;
			playerData[8] += 10;

			if (bossData[7] > 0)
				bossData[7]--;
			else
			{
				bossData[6]--;
				if (bossData[6] <= 0)
				{
					drawBossfight(true);
					bossData[0] = 0;
					entitySpawnerData[6] = entitySpawnerData[7];
					playerData[4] = 1;
				}
			}
			deleteBullet(bulletIndex);
		}
	}
}

// Updates every single bullet, moving them along and checking for collision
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
				if (bulletList[i][1] > windowArea.right + 200)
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

// Draws the bullet according to its type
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
			myRect(prevX, prevY - 4, prevX + 40, prevY + 4, palette[2], palette[2]);
		else if (type == 1)
			myRect(prevX, prevY - 10, prevX + 2000, prevY + 10, palette[2], palette[2]);

		if (isDestroying == false)
		{
			if (type == 0)
				myRect(x, y - 4, x + 40, y + 4, palette[9], palette[9]);
			else if (type == 1)
				myRect(x, y - 10, x + 2000, y + 10, palette[10], palette[10]);
		}

		bulletList[bulletIndex][3] = x;
		bulletList[bulletIndex][4] = y;
		bulletList[bulletIndex][5] = 0;
	}
}

// Removes a bullet from the list of bullets 
void deleteBullet(int bulletIndex)
{
	bulletList[bulletIndex][5] = 1;
	drawBullet(bulletIndex, true);
	bulletList[bulletIndex][0] = -1;
}

// Adds an entity into the list of entities, initializing their values. spawnX allows overriding of entity spawn, -1 is default
void addEntity(int type, int lane, int spawnX)
{
	// Keep lane between 0 and 2
	if (lane < 0) lane = 0;
	if (lane > 2) lane = 2;

	// Default spawn x
	if (spawnX == -1)
		spawnX = windowArea.right;

	for (int i = 0; i < entityCountLimit; i++)
	{
		if (entityList[i][0] == -1)
		{
			entityList[i][0] = type;
			entityList[i][1] = spawnX;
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

// Draws an entity according to its type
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
		if (type == 0)
		{
			myRect(prevX, prevY - 30, prevX + 60, prevY + 30, palette[2], palette[2]);
		}
		else if (type == 1)
		{
			myEllipse(prevX - 4, prevY - 29, prevX + 26, prevY + 11, palette[2], palette[2]);
			myEllipse(prevX - 8, prevY + 4, prevX + 30, prevY + 31, palette[2], palette[2]);
			myEllipse(prevX + 50, prevY - 27, prevX + 68, prevY + 11, palette[2], palette[2]);
			myEllipse(prevX, prevY - 30, prevX + 60, prevY + 25, palette[2], palette[2]);
		}
		else if (type == 2)
		{
			myRect(prevX - 30, prevY, prevX + 20, prevY + 30, palette[2], palette[2]);
			myRect(prevX + 20, prevY - 30, prevX + 60, prevY + 30, palette[2], palette[2]);
			myLine(prevX - 30, prevY, prevX + 20, prevY - 30, palette[2]);
			myRect(prevX + 60, prevY - 18, prevX + 68, prevY + 18, palette[2], palette[2]);
		}
		else
		{
			myRect(prevX, prevY - 40, prevX + 80, prevY + 40, palette[2], palette[2]);
			myRect(prevX + 80, prevY - 32, prevX + 90, prevY + 32, palette[2], palette[2]);
			myRect(prevX + 90, prevY - 18, prevX + 100, prevY + 18, palette[2], palette[2]);
			myLine(prevX - 20, prevY, prevX, prevY - 40, palette[2]);
			myLine(prevX - 20, prevY, prevX, prevY + 40, palette[2]);
		}

		// Draw at the new position.
		if (isDestroying == false && type != -1 && x >= 205)
		{
			if (type == 0)
			{
				myRect(x, y - 30, x + 60, y + 30, palette[7], palette[8]);
				myLine(x, y - 31, x + 59, y + 29, palette[7]);
				myLine(x, y + 29, x + 59, y - 31, palette[7]);
			}
			else if (type == 1)
			{
				myEllipse(x - 4, y - 29, x + 26, y + 11, palette[5], palette[6]);
				myEllipse(x - 8, y + 4, x + 30, y + 31, palette[5], palette[6]);
				myEllipse(x + 50, y - 27, x + 68, y + 11, palette[5], palette[6]);
				myEllipse(x, y - 30, x + 60, y + 25, palette[5], palette[6]);
			}
			else if (type == 2)
			{
				myRect(x - 30, y, x + 20, y + 30, palette[5], palette[6]);
				myRect(x + 20, y - 30, x + 60, y + 30, palette[5], palette[6]);
				myLine(x - 30, y, x + 20, y - 30, palette[5]);
				myRect(x + 60, y - 18, x + 68, y + 18, palette[5], palette[6]);
			}
			else
			{
				myRect(x, y - 40, x + 80, y + 40, palette[5], palette[6]);
				myRect(x + 80, y - 32, x + 90, y + 32, palette[5], palette[6]);
				myRect(x + 90, y - 18, x + 100, y + 18, palette[5], palette[6]);
				myLine(x - 20, y, x, y - 40, palette[5]);

				if (entityList[entityIndex][8] >= 2)
				{
					myLine(x - 20, y, x, y + 40, palette[5]);
				}
				else
				{
					myLine(x - 10, y + 20, x, y + 40, palette[5]);
					myLine(x + 79, y - 39, x + 40, y, palette[5]);
					myLine(x + 1, y + 39, x + 20, y + 30, palette[5]);
				}
			}
		}


		entityList[entityIndex][3] = x;
		entityList[entityIndex][4] = y;
		entityList[entityIndex][5] = 0;
	}
}

// Updates every single entity, moving them along and performing actions if the player is reached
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
				if (entityList[i][1] <= 200)
				{
					if (entityList[i][0] == 0)
					{
						playerData[7] = rand() % 2;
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
								myRect(0, 0, 2000, 2000, palette[2], palette[2]);
								playLoseSound();
								return;
							}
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

// Deletes an entity from the list of entities
void deleteEntity(int entityIndex)
{
	entityList[entityIndex][5] = 1;     // make sure it gets erased
	drawEntity(entityIndex, true);      // erase it from the screen
	entityList[entityIndex][0] = -1;    // entity no longer exists
}

// Restarts the game, reintializing values and clearing the screen
void restartGame(bool isHardcore)
{
	playWinSound();
	system("cls");
	ClearScreen();
	myRect(0, 0, 2000, 2000, palette[2], palette[2]);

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
	inHardcore = isHardcore;
}

// Displays the main menu and handles input for the options
void displayMainMenu(int& selectedOption, bool& menuDrawn)
{
	if (!menuDrawn)
	{
		myRect(0, 0, 2000, 2000, palette[2], palette[2]);

		char title[] = "COSMIC SENTRY";
		myDrawTextWithFont(windowArea.right / 2 - 200, middleLaneY - 200, 60, title, RGB(255, 255, 255), palette[2]);

		char options[3][50] = { "PLAY", "HARDCORE", "EXIT" };
		int optionCount = 3;

		for (int i = 0; i < optionCount; i++)
		{
			int y = middleLaneY + i * 80;
			COLORREF textColor = (i == selectedOption) ? RGB(255, 210, 0) : RGB(200, 200, 200);
			myDrawTextWithFont(windowArea.right / 2 - 100, y, 30, options[i], textColor, palette[2]);
		}

		char hint[] = "UP/DOWN to navigate";
		char hint2[] = "ENTER to select";
		myDrawText(windowArea.right / 2 - 150, middleLaneY + 280, 20, hint, RGB(150, 150, 150), palette[2]);
		myDrawText(windowArea.right / 2 - 145, middleLaneY + 300, 20, hint2, RGB(150, 150, 150), palette[2]);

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
			gameState = 3;
			inHardcore = false;
			menuDrawn = false;
		}
		else if (selectedOption == 1)
		{
			gameState = 3;
			inHardcore = true;
			menuDrawn = false;
		}
		else if (selectedOption == 2)
		{
			running = false;
		}
		keyPress = 0;
	}
}

// Loads the highscore from a text file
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

// Saves the highscore to a text file
void saveHighscore()
{
	ofstream outFile("highscore.txt");

	if (!outFile)
	{
		cout << "Error opening file for writing!"<<endl;
	}
	else
	{
		outFile << playerData[9];
		outFile.close();
	}
}

// Function that runs every frame, spawns entities and decreases spawn times and increases chance of different enemies as more and more spawn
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
				entitySpawnerData[2] = clamp(entitySpawnerData[2] - 4, 4, 999);
				entitySpawnerData[3] = clamp(entitySpawnerData[3] - 7, 36, 999);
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
			bossData[1] = windowArea.right + 100;
			bossData[2] = middleLaneY;
			bossData[3] = bossData[1];
			bossData[4] = bossData[2];
			bossData[5] = 1;

			bossData[6] = 20;
			bossData[7] = 0;
			bossData[8] = 2;
			bossData[9] = bossData[10];
			bossData[11] = bossData[12];
			bossData[13] = bossData[14];
		}
		else
		{
			entitySpawnerData[6]--;
		}
	}
}

// Basic function to keep a value between two values
int clamp(int value, int min, int max)
{
	if (value > max)
		return max;
	else if (value < min)
		return min;
	else
		return value;
}

// Handles the logic of the bossfight, when and how to spawn its enemies and when to raise its shield using timers
void updateBossfight()
{
	if (bossData[9] <= 0)
	{
		if (bossData[17] == 0)
		{
			bossData[15] = rand() % 3 + 1;
			bossData[16] = rand() % 3;
			bossData[17] = 1;
		}
		if (bossData[11] > 0)
		{
			if (bossData[13] <= 0)
			{
				if (bossData[15] == bossData[11] && bossData[16] == 0)
					addEntity(0, 0, windowArea.right - 150);
				else
					addEntity(rand() % 3 + 1, 0, windowArea.right - 150);

				if (bossData[15] == bossData[11] && bossData[16] == 1)
					addEntity(0, 1 , windowArea.right - 150);
				else
					addEntity(rand() % 3 + 1, 1, windowArea.right - 150);

				if (bossData[15] == bossData[11] && bossData[16] == 2)
					addEntity(0, 2, windowArea.right - 150);
				else
					addEntity(rand() % 3 + 1, 2, windowArea.right - 150);


				bossData[13] = bossData[14];
				bossData[11]--;
				bossData[5] = 1;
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
			bossData[17] = 0;

			if (bossData[8] <= 0)
			{
				bossData[7] = 5;
				bossData[8] = 2;
				bossData[5] = 1;
			}
		}
	}
	else
	{
		bossData[9]--;
	}

	drawBossfight(false);
}

// Converts an integer into a character array containing its digits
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

// Draws the boss and its shield if it is up
void drawBossfight(bool isDestroying)
{
    if (bossData[0] != 1)
        return;

    int x = bossData[1];
    int y = bossData[2];
    int prevX = bossData[3];
    int prevY = bossData[4];

    if (bossData[5] == 1)
    {
        myRect(prevX - 200, prevY - 400, prevX + 200, prevY + 400, palette[2], palette[2]);

        if (isDestroying == false && x >= 205)
        {     
			myRect(x - 120, y - 350, x + 120, y + 350, palette[11], palette[12]);

			myRect(x - 160, y - 300, x - 120, y - 50, palette[11], palette[12]);
			myRect(x - 160, y + 50, x - 120, y + 300, palette[11], palette[12]);

			myRect(x + 120, y - 300, x + 180, y - 200, palette[11], palette[12]);
			myRect(x + 120, y - 50, x + 180, y + 50, palette[11], palette[12]);
			myRect(x + 120, y + 200, x + 180, y + 300, palette[11], palette[12]);

			myLine(x - 20, y - 300, x - 60, y - 50, palette[11]);
			myLine(x - 60, y + 50, x - 20, y + 300, palette[11]);

			myLine(x - 60, y - 300, x - 60, y - 50, palette[11]);
			myLine(x - 60, y + 50, x - 60, y + 300, palette[11]);

			myLine(x - 20, y - 300, x - 60, y - 300, palette[11]);
			myLine(x - 20, y + 300, x - 60, y + 300, palette[11]);

			myRect(x - 55, y - 185, x - 45, y - 165, palette[11], palette[11]);
			myRect(x - 55, y + 185, x - 45, y + 165, palette[11], palette[11]);
            
            if (bossData[7] > 0)
            {
				myRect(x - 200, y - 400, x - 180, y + 400, palette[11], palette[11]);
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

// Displays the game over screen and handles the input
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
	char gameOverPlayerText[] = "Player:";
	if (!drawn)
	{
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY - 100, 60, gameOverText, RGB(255, 50, 50), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY, 30, scoreText, RGB(255, 210, 0), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 40, middleLaneY, 30, scoreCharArray, RGB(255, 210, 0), palette[2]);
	    myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY - 40, 30, gameOverPlayerText, RGB(255, 255, 255), palette[2]);
        myDrawTextWithFont(windowArea.right / 2 - 30, middleLaneY - 40, 30, playerName, RGB(255, 255, 255), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 80, 30, highScoreText, RGB(0, 255, 100), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 + 10, middleLaneY + 80, 30, highscoreCharArray, RGB(0, 255, 100), palette[2]);

		char options[3][50] = { "RESTART", "MAIN MENU", "EXIT" };
		int optionCount = 3;

		for (int i = 0; i < optionCount; i++)
		{
			int y = middleLaneY + 180 + i * 60;
			COLORREF textColor = (i == selectedOption) ? RGB(255, 210, 0) : RGB(200, 200, 200);
			myDrawTextWithFont(windowArea.right / 2 - 100, y, 40, options[i], textColor, palette[2]);
		}

		char hint[] = "ENTER to retry, ESC for menu";
		myDrawText(windowArea.right / 2 - 50, middleLaneY + 800, 20, hint, RGB(150, 150, 150), palette[2]);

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
			restartGame(inHardcore);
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

// Asks for the player's name on startup
void askPlayerName()
{
 cout << "=============================" << endl;
 cout << " COSMIC SENTRY " << endl;
 cout << "=============================" << endl << endl;
 cout << "Enter your name (max 15 characters): ";

 cin.getline(playerName, playerNameLimit);

 if (cin.fail())
 {
  cin.clear();
  cin.ignore(1000, '\n');
 }

 if (playerName[0] == '\0')
 {
  playerName[0] = 'P'; playerName[1] = 'l'; playerName[2] = 'a'; playerName[3] = 'y';
  playerName[4] = 'e'; playerName[5] = 'r'; playerName[6] = '\0';
 }
}

// Displays the controls screen, waiting for enter to begin the game
void displayControls(bool& menuDrawn)
{
	char controlsText[] = "CONTROLS:";
	char moveText[] = "Up and Down = Move";
	char shootText[] = "Z = Shoot";
	char powerupText[] = "X = Use powerup";
	char pauseText[] = "P = Pause game";
	char menuText[] = "M = Return to menu";
	char escText[] = "Esc = Stop game";
	char powerupHint[] = "Blue box = Powerup";
	char enterHint[] = "Continue with Enter";

	if (!menuDrawn)
	{
		myRect(0, 0, 2000, 2000, palette[2], palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY - 140, 60, controlsText, RGB(255, 255, 255), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY - 50, 30, moveText, RGB(180, 180, 180), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY, 30, shootText, RGB(180, 180, 180), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 50, 30, powerupText, RGB(180, 180, 180), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 100, 30, pauseText, RGB(180, 180, 180), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 150, 30, menuText, RGB(180, 180, 180), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 200, 30, escText, RGB(180, 180, 180), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 250, 30, powerupHint, RGB(255, 180, 0), palette[2]);
		myDrawTextWithFont(windowArea.right / 2 - 150, middleLaneY + 380, 40, enterHint, RGB(200, 200, 200), palette[2]);
		menuDrawn = true;
	}

	if (keyPress == 13) // 13 is the ASCII  of ENTER  key
	{
		menuDrawn = false;
		restartGame(inHardcore);
	}
}