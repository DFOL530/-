#include <iostream>
#include <windows.h>
#include <conio.h>
using namespace std;

// 全局变量
const int WIDTH = 30;   // 游戏区域宽度
const int HEIGHT = 20;  // 游戏区域高度

// 蛇的方向
enum Dir { STOP = 0, LEFT, RIGHT, UP, DOWN };
Dir dir;

// 蛇身体坐标
int snakeX[100], snakeY[100];
int len = 1;    // 蛇初始长度
int foodX, foodY;// 食物坐标
int score = 0;  // 分数

// 隐藏控制台光标
void HideCursor()
{
	CONSOLE_CURSOR_INFO cursor_info = { 1, 0 };
	SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursor_info);
}

// 设置光标位置
void SetPos(int x, int y)
{
	COORD coord;
	coord.X = x;
	coord.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

// 初始化游戏
void InitGame()
{
	dir = STOP;
	// 蛇出生在屏幕中间
	snakeX[0] = WIDTH / 2;
	snakeY[0] = HEIGHT / 2;
	
	// 随机生成食物
	foodX = rand() % WIDTH;
	foodY = rand() % HEIGHT;
	
	score = 0;
	len = 1;
}

// 绘制游戏界面
void Draw()
{
	SetPos(0, 0); // 光标回到左上角
	
	// 上边界
	for (int i = 0; i < WIDTH + 2; i++)
		cout << "#";
	cout << endl;
	
	// 游戏主体区域
	for (int y = 0; y < HEIGHT; y++)
	{
		for (int x = 0; x < WIDTH; x++)
		{
			// 左边界
			if (x == 0)
				cout << "#";
			
			// 画蛇头
			if (x == snakeX[0] && y == snakeY[0])
				cout << "O";
			// 画蛇身体
			else
			{
				bool isBody = false;
				for (int i = 1; i < len; i++)
				{
					if (snakeX[i] == x && snakeY[i] == y)
					{
						cout << "o";
						isBody = true;
					}
				}
				// 画食物
				if (!isBody)
				{
					if (x == foodX && y == foodY)
						cout << "F";
					else
						cout << " ";
				}
			}
			
			// 右边界
			if (x == WIDTH - 1)
				cout << "#";
		}
		cout << endl;
	}
	
	// 下边界
	for (int i = 0; i < WIDTH + 2; i++)
		cout << "#";
	cout << endl;
	
	// 显示分数
	cout << "分数: " << score << endl;
	cout << "操作: 方向键控制蛇移动 | 按 ESC 退出游戏" << endl;
}

// 键盘控制
void Input()
{
	if (_kbhit()) // 检测是否有按键按下
	{
		switch (_getch())
		{
			case 72: dir = UP;    break;  // 上方向键
			case 80: dir = DOWN;  break;  // 下方向键
			case 75: dir = LEFT;  break;  // 左方向键
			case 77: dir = RIGHT; break;  // 右方向键
			case 27: exit(0);              // ESC 退出
		}
	}
}

// 游戏逻辑更新
void Logic()
{
	// 身体跟随头部移动（从后往前更新）
	for (int i = len - 1; i > 0; i--)
	{
		snakeX[i] = snakeX[i - 1];
		snakeY[i] = snakeY[i - 1];
	}
	
	// 蛇头移动
	switch (dir)
	{
		case LEFT:  snakeX[0]--; break;
		case RIGHT: snakeX[0]++; break;
		case UP:    snakeY[0]--; break;
		case DOWN:  snakeY[0]++; break;
		default: break;
	}
	
	// 撞墙判断（游戏结束）
	if (snakeX[0] < 0 || snakeX[0] >= WIDTH || snakeY[0] < 0 || snakeY[0] >= HEIGHT)
	{
		SetPos(0, HEIGHT + 5);
		cout << "游戏结束！撞到边界！" << endl;
		Sleep(2000);
		exit(0);
	}
	
	// 撞到自己身体（游戏结束）
	for (int i = 1; i < len; i++)
	{
		if (snakeX[0] == snakeX[i] && snakeY[0] == snakeY[i])
		{
			SetPos(0, HEIGHT + 5);
			cout << "游戏结束！吃到自己！" << endl;
			Sleep(2000);
			exit(0);
		}
	}
	
	// 吃到食物
	if (snakeX[0] == foodX && snakeY[0] == foodY)
	{
		score += 10;
		len++;
		// 重新生成食物
		foodX = rand() % WIDTH;
		foodY = rand() % HEIGHT;
	}
}

int main()
{
	HideCursor();
	InitGame();
	
	// 游戏主循环
	while (true)
	{
		Draw();
		Input();
		Logic();
		Sleep(120); // 控制游戏速度，数值越小越快
	}
	
	return 0;
}
