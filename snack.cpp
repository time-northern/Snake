#include <graphics.h>
#include <cstdio>
#include <windows.h>
#include <cstdlib>
#include <string>
#include <sstream>
#include <ctime>
#include <iostream>
using namespace std;

#define UP 115
#define DOWN 119
#define LEFT 97
#define RIGHT 100
int game = 1;
int chinax;
int chinay;
int dir = DOWN;
int x[100] = {0};
int y[100] = {0};
int len = 1;
int score = 0;
int speed;
int speedx;
int speedy;
int p[37] = {40, 60, 80, 100, 120, 140, 40, 40, 40, 160, 180, 200, 220, 240, 260, 280, 500, 500, 500, 500, 500, 500, 500, 520, 520, 520, 520, 520, 500, 480, 460, 440, 420};
int q[37] = {300, 300, 300, 300, 300, 300, 320, 340, 360, 100, 100, 100, 100, 100, 100, 100, 60, 80, 100, 120, 140, 160, 180, 460, 480, 500, 520, 540, 540, 540, 540, 540, 540};
//"obstacle coordinates

int main()
{
	int choose;
	cin >> choose;
	if (choose == 1)
	{
		speed = 200;
	}
	else if (choose == 2)
	{
		speed = 350;
	}
	else if (choose == 3)
	{
		speed = 500;
	}
	else
		cout << "error";
	initgraph(800, 600);
	setbkcolor(WHITE);

	PIMAGE snakeHead = newimage();
	PIMAGE snakeHeadDown = newimage();
	PIMAGE snakeHeadUp = newimage();
	PIMAGE snakeHeadRight = newimage();
	PIMAGE snakeHeadLeft = newimage();
	PIMAGE snakeTail = newimage();
	PIMAGE wall = newimage();
	PIMAGE china = newimage();
	PIMAGE speedpic = newimage();
	getimage(snakeHead, "./img/snakeHead.png");
	getimage(snakeHeadDown, "./img/snakeHeadUp.png");
	getimage(snakeHeadUp, "./img/snakeHeadDown.png");
	getimage(snakeHeadRight, "./img/snakeHeadRight.png");
	getimage(snakeHeadLeft, "./img/snakeHeadLeft.png");
	getimage(snakeTail, "./img/snakeTail.png");
	getimage(wall, "./img/wall.png");
	getimage(china, "./img/china.png");
	getimage(speedpic, "./img/speedpic.png");
	x[0] = 300;
	y[0] = 300;

	// refresh_food();
	bool valid_position = false;
	while (!valid_position)
	{
		srand(static_cast<unsigned int>(time(0)));
		int random = (rand() + 15) % 28 + 1;
		chinax = 20 * ((random + 5) % 28 + 1);
		chinay = 20 * random;
		valid_position = true;

		for (int i = 0; i < len; i++)
		{
			if (chinax == x[i] && chinay == y[i])
			{
				valid_position = false;
				break;
			}
		}
		for (int i = 0; i < 37; i++)
		{
			if (chinax == p[i] && chinay == q[i])
			{
				valid_position = false;
				break;
			}
		}
	}

	// refresh_fruit
	valid_position = false;
	while (!valid_position)
	{
		srand(static_cast<unsigned int>(time(0)));
		int random = rand() % 28 + 1;
		speedx = 20 * random;
		speedy = 20 * ((random + 5) % 28 + 1);
		valid_position = true;

		for (int i = 0; i < len; i++)
		{
			if (speedx == x[i] && speedy == y[i])
			{
				valid_position = false;
				break;
			}
		}
		for (int i = 0; i < 37; i++)
		{
			if (speedx == p[i] && speedy == q[i])
			{
				valid_position = false;
				break;
			}
		}
		if (chinax == speedx && chinay == speedy)
		{
			valid_position = false;
		}
	}

	while (game)
	{
		cleardevice();

		// drawGraphicalUserInterface();
		for (int i = 0; i < 600; i += 20)
		{
			putimage(i, 0, wall);
		}
		for (int i = 1; i < 600; i += 19)
		{
			putimage(0, i, wall);
			putimage(581, i, wall);
		}

		for (int i = 0; i < 600; i += 20)
		{
			putimage(i, 580, wall);
		}
		for (int i = 0; i < 37; i++)
		{
			putimage(p[i], q[i], wall);
		}

		putimage(chinax, chinay, china);
		putimage(speedx, speedy, speedpic);
		setcolor(RED);
		setfont(40, 0, "Consolas");
		outtextxy(605, 100, "Snake Game");
		setcolor(BLACK);
		setfont(30, 0, "Consolas");
		outtextxy(605, 200, "Scores:");
		setfont(30, 0, "Consolas");
		outtextxy(605, 350, "W:up  S:down");
		outtextxy(605, 400, "A:left D:right");
		ostringstream oss;
		oss << score;
		string scoreText = oss.str();
		outtextxy(700, 200, scoreText.c_str());

		// move();
		putimage(x[0], y[0], snakeHead);
		for (int i = 1; i < len; i++)
		{
			putimage(x[i], y[i], snakeTail);
		}
		score += len; // score up!
		// input();
		while (kbhit())
		{
			switch (getch())
			{
			case UP:
				dir = UP;
				snakeHead = snakeHeadUp;
				break;
			case DOWN:
				dir = DOWN;
				snakeHead = snakeHeadDown;
				break;
			case LEFT:
				dir = LEFT;
				snakeHead = snakeHeadLeft;
				break;
			case RIGHT:
				dir = RIGHT;
				snakeHead = snakeHeadRight;
				break;
			case 'x':
				game = 0;
				break;
			}
		}

		// logic1();	Determine the position of the snake's head
		Sleep(speed);
		int prevx = x[0];
		int prevy = y[0];
		int tempx;
		int tempy;
		x[0] = x[0] + 20 * (dir == RIGHT) - 20 * (dir == LEFT);
		y[0] = y[0] + 20 * (dir == UP) - 20 * (dir == DOWN); // 20 is a pixel grid occupied by an image

		// refresh_food()
		if (x[0] == chinax && y[0] == chinay)
		{
			len++;
			bool valid_position = false;
			while (!valid_position)
			{
				srand(static_cast<unsigned int>(time(0)));
				int random = (rand() + 14) % 28 + 1;
				chinax = 20 * ((random + 5) % 28 + 1);
				chinay = 20 * random;
				valid_position = true;

				for (int i = 0; i < len; i++)
				{
					if (chinax == x[i] && chinay == y[i])
					{
						valid_position = false;
						break;
					}
				}
				for (int i = 0; i < 37; i++)
				{
					if (chinax == p[i] && chinay == q[i])
					{
						valid_position = false;
						break;
					}
				}
				if (chinax == speedx && chinay == speedy)
				{
					valid_position = false;
				}
			}
		}

		// refresh_fruit
		if (x[0] == speedx && y[0] == speedy)
		{
			speed -= 80;
			valid_position = false;
			while (!valid_position)
			{
				srand(static_cast<unsigned int>(time(0)));
				int random = rand() % 28 + 1;
				speedx = 20 * random;
				speedy = 20 * ((random + 5) % 28 + 1);
				valid_position = true;

				for (int i = 0; i < len; i++)
				{
					if (speedx == x[i] && speedy == y[i])
					{
						valid_position = false;
						break;
					}
				}
				for (int i = 0; i < 37; i++)
				{
					if (speedx == p[i] && speedy == q[i])
					{
						valid_position = false;
						break;
					}
				}
				if (chinax == speedx && chinay == speedy)
				{
					valid_position = false;
				}
			}
		}

		// logic2() movement and death checking
		if (x[0] == 580 || y[0] == 580 || x[0] == 0 || y[0] == 0)
			game = 0;
		else
		{
			for (int i = 1; i < len; i++)
			{
				tempx = x[i];
				tempy = y[i];
				x[i] = prevx;
				y[i] = prevy;
				prevx = tempx;
				prevy = tempy;
			}
		}
		for (int i = 1; i < len; i++)
		{
			if (x[0] == x[i] && y[0] == y[i])
			{
				game = 0;
			}
		}
		for (int i = 0; i < 37; i++)
		{
			if (x[0] == p[i] && y[0] == q[i])
			{
				game = 0;
			}
		}
	}

	getch();
	closegraph();
	return 0;
}
