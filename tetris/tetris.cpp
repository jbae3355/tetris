#include<stdio.h>
#include<time.h>
#include<stdlib.h>

#ifdef _WIN32
// ---------- Windows ----------
#include<Windows.h>  // gotoxy
#include<conio.h>  // kbhit, getch

void init_console() {}

void gotoxy(int x, int y)
{
	COORD Pos;
	Pos.X = x;
	Pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), Pos);
}

void setcolor(int text_color, int bg_color)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text_color + (bg_color << 4));
}

#else
// ---------- macOS / Linux ----------
#include<unistd.h>      // read, usleep
#include<termios.h>     // 터미널 입력 모드 변경
#include<sys/select.h>  // select: 키 입력이 있는지 확인
#include<signal.h>      // Ctrl+C 처리

static struct termios original_term;

// 게임이 끝나면 터미널을 원래 상태로 되돌린다
static void restore_console()
{
	tcsetattr(STDIN_FILENO, TCSANOW, &original_term);
	const char reset[] = "\033[0m\033[?25h\n";  // 색 초기화, 커서 다시 보이기
	write(STDOUT_FILENO, reset, sizeof(reset) - 1);
}

static void on_ctrl_c(int sig)
{
	restore_console();
	_exit(128 + sig);
}

// 엔터 없이 키 한 개씩 읽고, 누른 키가 화면에 찍히지 않게 한다
void init_console()
{
	tcgetattr(STDIN_FILENO, &original_term);
	struct termios raw = original_term;
	raw.c_lflag &= ~(ICANON | ECHO);
	tcsetattr(STDIN_FILENO, TCSANOW, &raw);
	atexit(restore_console);
	signal(SIGINT, on_ctrl_c);
	printf("\033[2J\033[?25l");  // 화면 지우기, 커서 숨기기
}

// ANSI 이스케이프 코드로 커서 이동 (터미널 좌표는 1부터 시작)
void gotoxy(int x, int y)
{
	printf("\033[%d;%dH", y + 1, x + 1);
}

// Windows 색 번호(0~15)를 ANSI 색 코드로 바꿔서 출력
void setcolor(int text_color, int bg_color)
{
	static const int ansi[8] = { 0, 4, 2, 6, 1, 5, 3, 7 };  // Windows는 BGR, ANSI는 RGB 순서
	int fg = (text_color & 8 ? 90 : 30) + ansi[text_color & 7];
	int bg = (bg_color & 8 ? 100 : 40) + ansi[bg_color & 7];
	printf("\033[%d;%dm", fg, bg);
}

// 눌린 키가 있으면 1, 없으면 0 (기다리지 않음)
int _kbhit()
{
	struct timeval tv = { 0, 0 };
	fd_set fds;
	FD_ZERO(&fds);
	FD_SET(STDIN_FILENO, &fds);
	return select(STDIN_FILENO + 1, &fds, NULL, NULL, &tv) > 0;
}

int _getch()
{
	unsigned char c;
	return read(STDIN_FILENO, &c, 1) == 1 ? c : EOF;
}

// Windows의 Sleep은 밀리초 단위. 잠들기 전에 화면 출력을 내보낸다
void Sleep(unsigned int ms)
{
	fflush(stdout);
	usleep(ms * 1000);
}
#endif





int x = 3;
int y = 1;
int count = 0;
int rotate_index = 0;
int block_index = 0;

#define lgrey 7
#define red 4
#define blue 1
#define green 2
#define cyan 11
#define yellow 14
char block_color[7] = { red, blue, green, cyan, yellow, 13, 5 };


// 내려올 블럭 지정
//char block[4][4] = {
//	{0,0,0,0},
//	{0,1,0,0},
//	{0,1,1,1},
//	{0,0,0,0}
//};



// 블럭의 회전 배열 지정
char block[7][4][4][4] =
{
	// 첫 번째 블럭
	{
		{
			{0,0,0,0},
			{0,1,0,0},
			{0,1,1,1},
			{0,0,0,0}
		},
		{
			{0,1,1,0},
			{0,1,0,0},
			{0,1,0,0},
			{0,0,0,0}
		},
		{
			{0,0,0,0},
			{0,1,1,1},
			{0,0,0,1},
			{0,0,0,0}
		},
		{
			{0,0,1,0},
			{0,0,1,0},
			{0,1,1,0},
			{0,0,0,0}
		}
	},
	// 두 번째 블럭
	{
		{
			{0,0,0,0},
			{0,1,1,0},
			{0,1,1,0},
			{0,0,0,0}
		},
		{
			{0,0,0,0},
			{0,1,1,0},
			{0,1,1,0},
			{0,0,0,0}
		},
		{
			{0,0,0,0},
			{0,1,1,0},
			{0,1,1,0},
			{0,0,0,0}
		},
		{
			{0,0,0,0},
			{0,1,1,0},
			{0,1,1,0},
			{0,0,0,0}
		}
	},
	// 세 번째 블럭
	{
		{
			{0,1,0,0},
			{0,1,0,0},
			{0,1,0,0},
			{0,1,0,0}
		},
		{
			{0,0,0,0},
			{1,1,1,1},
			{0,0,0,0},
			{0,0,0,0}
		},
		{
			{0,1,0,0},
			{0,1,0,0},
			{0,1,0,0},
			{0,1,0,0}
		},
		{
			{0,0,0,0},
			{1,1,1,1},
			{0,0,0,0},
			{0,0,0,0}
		}
	},
	// 네 번째 블럭
	{
		{
			{0,0,0,0},
			{0,0,1,0},
			{1,1,1,0},
			{0,0,0,0}
		},
		{
			{0,1,0,0},
			{0,1,0,0},
			{0,1,1,0},
			{0,0,0,0}
		},
		{
			{0,0,0,0},
			{0,1,1,1},
			{0,1,0,0},
			{0,0,0,0}
		},
		{
			{0,1,1,0},
			{0,0,1,0},
			{0,0,1,0},
			{0,0,0,0}
		}
	},
	// 다섯 번째 블럭
	{
		{
			{ 0,0,0,0 },
			{ 0,0,1,1 },
			{ 0,1,1,0 },
			{ 0,0,0,0 }
		},
		{
			{0,1,0,0},
			{0,1,1,0},
			{0,0,1,0},
			{0,0,0,0}
		},
		{
			{ 0,0,0,0 },
			{ 0,0,1,1 },
			{ 0,1,1,0 },
			{ 0,0,0,0 }
		},
		{
			{0,1,0,0},
			{0,1,1,0},
			{0,0,1,0},
			{0,0,0,0}
		}
	},
	// 여섯 번째 블럭
	{
		{
			{ 0, 0, 0, 0 },
			{ 0,0,1,0 },
			{ 0,1,1,1 },
			{ 0,0,0,0 }
		},
		{
			{0,0,0,0},
			{0,0,1,0},
			{0,0,1,1},
			{0,0,1,0}
		},
		{
			{ 0,0,0,0 },
			{ 0,1,1,1 },
			{ 0,0,1,0 },
			{ 0,0,0,0 }
		},
		{
			{0,0,1,0},
			{0,1,1,0},
			{0,0,1,0},
			{0,0,0,0}
		}
	},
	// 일곱 번째 블럭
	{
		{
			{ 0, 0, 0, 0 },
			{ 0,1,1,0 },
			{ 0,0,1,1 },
			{ 0,0,0,0 }
		},
		{
			{0,0,0,0},
			{0,0,1,0},
			{0,1,1,0},
			{0,1,0,0}
		},
		{
			{ 0, 0, 0, 0 },
			{ 0,1,1,0 },
			{ 0,0,1,1 },
			{ 0, 0 , 0 , 0 }
		},
		{
			{ 0 , 1 , 0 , 0 },
			{ 1 , 1 , 0 , 0 },
			{ 1 , 0 , 0 , 0 },
			{ 0 , 0 , 0 , 0 }
		}
	}
};


// 배경 지정
const int n = 20;
char background[n][n];

void make_frame()
{
	for (int i = 0; i < n; i++)
	{
		for (int j = 0; j < n; j++)
		{
			if (i == 0 || i == n - 1 || j == 0 || j == n - 1)
			{
				background[j][i] = 1;
			}
			else
			{
				background[j][i] = 0;
			}
		}
	}
}


// 블럭이 내리기1: 원래의 블럭 지우는 함수
void delete_block(int xx, int yy)
{
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[block_index][rotate_index][j][i] == 1)
			{
				gotoxy(i + xx, j + yy);
				printf("-");
			}
			/*else
			{
				gotoxy(i + xx, j + yy);
				printf("-");
			}*/
		}
		// printf("\n");  gotoxy를 사용하면 이 줄바꿈을 지워도 된다
	}
}

// 블럭 내리기2: 내리기1에서 블럭이 지워진 자리의 바로 아랫줄에 원래 모양과 같은 새 블럭을 생성하는 함수
void make_block(int xx, int yy)  // 여기의 x, y는 바로 윗줄에 있는 x, y와 다름. 여기의 x, y는 이 함수에서만 사용되는 인자임.
{
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[block_index][rotate_index][j][i] == 1)
			{	
				setcolor(block_color[block_index], 0);
				/*if (block_index == 0)
				{
					setcolor(4, 0);
				}
				else if (block_index == 1)
				{
					setcolor(2, 0);
				}
				else if (block_index == 2)
				{
					setcolor(6, 0);
				}*/
				gotoxy(i + xx, j + yy);
				printf("*");
				setcolor(lgrey, 0);
			}
			/*else
			{
				gotoxy(i + xx, j + yy);
				printf("-");
			}*/
		}
		// printf("\n");  gotoxy를 사용하면 이 줄바꿈을 지워도 된다
	}
}


// 내려오는 블럭을 배경에 포함시키는 함수. overlap_check!=0일 때 이 함수를 적용하면 블럭이 바닥에 닿아 멈췄을 때 블럭모양 그대로 배경이 되게 됨.
void insert_block()
{
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[block_index][rotate_index][j][i] == 1)
			{
				background[j + y][i + x] = block_index + 1;
			}
			/*if (block[block_index][rotate_index][j][i] == 1)
			{
				if (block_index == 0)
				{
					setcolor(4, 0);
				}
				else if (block_index == 1)
				{
					setcolor(2, 0);
				}
				background[j + y][i + x] = 1;
				gotoxy(i, j);
				printf("*");
			}*/
		}
	}
}


// 배경 만들기
void make_background()
{
	for (int j = 0; j < n; j++)
	{
		for (int i = 0; i < n; i++)
		{
			if (background[j][i] == 1 && (j == 0 || j == n-1 || i == 0 || i == n-1))
			{
				setcolor(lgrey, 0);
				gotoxy(i, j);
				printf("*");
			}
			else if (background[j][i] == block_index + 1)
			{
				setcolor(block_color[block_index], 0);
				gotoxy(i, j);
				printf("*");
			}
			/*else if (background[j][i] == 2)
			{
				setcolor(2, 0);
				gotoxy(i, j);
				printf("*");
			}
			else if (background[j][i] == 3)
			{
				setcolor(6, 0);
				gotoxy(i, j);
				printf("*");
			}*/
			else if (background[j][i] == 0)
			{
				setcolor(lgrey, 0);
				gotoxy(i, j);
				printf("-");
			}
		}
	}
}


// 배경 옆에 블럭이 내려오면서 바닥에 내려온 블럭이 배경에 삽입되는 과정을 보여주기 위해 배경을 복사해서 1,0 값으로 보여주는 함수. ( 굳이?? )
void make_background_value()
{
	for (int j = 0; j < n; j++)
	{
		for (int i = 0; i < n; i++)
		{
			if (background[j][i] == 1 && (j == 0 || j == n-1 || i == 0 || i == n-1))
			{
				setcolor(lgrey, 0);
				gotoxy(i + n+4, j);
				printf("1");
			}
			else if (background[j][i] == block_index+1)
			{
				setcolor(block_color[block_index], 0);
				gotoxy(i + n+4, j);
				printf("%d", block_index + 1);
			}

			//else if (background[j][i] == 1)
			//{
			//	setcolor(4, 0);
			//	gotoxy(i + 14, j);
			//	printf("1");
			//}
			//else if (background[j][i] == 2)
			//{
			//	setcolor(1, 0);
			//	gotoxy(i + 14, j);
			//	printf("2");
			//}
			//else if (background[j][i] == 3)
			//{
			//	setcolor(2, 0);
			//	gotoxy(i + 14, j);
			//	printf("3");
			//}

			else if (background[j][i] == 0)
			{
				gotoxy(i + n+4, j);
				setcolor(lgrey, 0);
				printf("0");
			}
		}
	}
}


void make_preview_block()
{
	/*if (block_index == 7)
	{
		block_index = 0;
	}*/
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			if (block[block_index+1][0][j][i] == 1)
			{
				setcolor(block_color[block_index+1], 0);
				gotoxy(i + 2 * (n + 4), j);
				printf("*");
				setcolor(lgrey, 0);
			}
		}
	}
}

void delete_preview_block()
{
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			//if (block[block_index + 1][rotate_index][j][i] == 1)
			//{
				gotoxy(i + 2 * (n + 4), j);
				printf(" ");
			//}
		}
	}
}



// 블럭이 내려오면서 배경과 겹치는지 확인하는 함수
int overlap_check(int xx, int yy)
{
	int count_overlap = 0;
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[block_index][rotate_index][j][i] != 0 && background[j + yy][i + xx] != 0)
			{
				/*setcolor(4, 0);
				gotoxy(i + 1 + xx, j + 1 + yy);
				printf("*");
				setcolor(lgrey, 0);*/

				count_overlap++;
			}
		}
	}

	gotoxy(0, n+3);
	printf("overlap count: %d\n", count_overlap);
	return count_overlap;
}

// 블럭이 "회전하면서" 내려오면서 배경과 겹치는지 확인하는 함수
int overlap_check_rotate(int rotate_index_local, int xx, int yy)
{
	int count_overlap = 0;
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[block_index][rotate_index_local][j][i] != 0 && background[j + yy][i + xx] != 0)
			{
				/*setcolor(4, 0);
				gotoxy(i + 1 + xx, j + 1 + yy);
				printf("*");
				setcolor(7, 0);*/

				count_overlap++;
			}
		}
	}

	//gotoxy(0, 13);
	//printf("overlap count: %d\n", count_overlap);
	return count_overlap;
}

// srand(time(NULL)); : 난수 초기화
// rand() % 3 +n;     : n부터 정수 3개 중 하나를 랜덤으로 뽑는 방법.
 







// 각 행에서 양끝을 제외한 각 열에 해당하는 원소가 모두 1인지 확인하고, 모두 1이면 그 행의 번호를 반환하는 함수. ( line_check2() )
int line_check()
{
	int count_block = 0;
	int line_number;
	for (int j = n-2; j > 0; j--)
	{
		for (int i = 0; i < n-2; i++)  // i=1; i<11로 해도 되는데, i=0;i<10이 포문이 10번 돌아감을 알 수 있어서 후자를 더 선호
		{
			if (background[j][i + 1] != 0)
			{
				count_block++;
			}
		}

		if (count_block == n-2)
		{
			line_number = j;
			break;
		}
		else
		{
			count_block = 0;
		}
	}
	
	return count_block;
}

int line_check2()
{
	int count_block = 0;
	int line_number = 0;
	for (int j = n-2; j > 0; j--)
	{
		for (int i = 0; i < n-2; i++)  // i=1; i<n-1로 해도 되는데, i=0;i<10이 포문이 10번 돌아감을 알 수 있어서 후자를 더 선호
		{
			if (background[j][i + 1] != 0)
			{
				count_block++;
			}
		}
		if (count_block == n-2)
		{
			line_number = j;
			break;
		}
		else
		{
			count_block = 0;
		}
	}
	return line_number;
}




// main function 시작 ------------------------------------------------------------------------------------------------
// main function 시작 ------------------------------------------------------------------------------------------------
// main function 시작 ------------------------------------------------------------------------------------------------
// main function 시작 ------------------------------------------------------------------------------------------------
// main function 시작 ------------------------------------------------------------------------------------------------




int main()
{
	init_console();
	make_frame();
	make_background();
	make_background_value();
	make_block(x, y);

	while (1)
	{
		if (count == 50)
		{
			count = 0;

			int count_overlap = overlap_check(x, y + 1);
			if (count_overlap == 0)
			{
				delete_block(x, y);
				y++;
				make_block(x, y);
			}

			else if (count_overlap != 0)
			{
				//srand(time(NULL));
				//rotate_index = rand() % 3;
				insert_block();
				make_background();
				make_background_value();


				// 채워진 줄은 지우는 과정
				while (1)
				{
					int count_block = line_check();
					int line_number = line_check2();
					if (count_block == n-2)
					{
						for (int j = line_number; j > 1; j--)
						{
							for (int i = 0; i < n-2; i++)
							{
								background[j][i + 1] = background[j - 1][i + 1];
							}
						}
					}

					if (count_block != n-2)
					{
						break;
					}
				}

				make_background();
				make_background_value();


				// 경계에 닿으면 블럭 멈추고 채워진 줄은 지운 다음(=위의 과정) 새로운 블럭을 떨어트리기 위해 값들을 초기화하는 과정
				x = 3;
				y = 1;
				rotate_index = 0;
				block_index++;
				if (block_index == 7)
				{
					block_index = 0;
				}
			}
			delete_preview_block();
			make_preview_block();
		}

		// kbhit 함수 시작 ----------------------------------------------
		if (_kbhit())
		{
			char key = _getch();

			if (key == 'w')
			{
				int rotate_index_temp = rotate_index;
				rotate_index_temp++;
				if (rotate_index_temp == 4)  // 회전 횟수 mod4
				{
					rotate_index_temp = 0;
				}

				int count_overlap_rotate = overlap_check_rotate(rotate_index_temp, x, y);
				if (count_overlap_rotate == 0)
				{
					delete_block(x, y);

					rotate_index++;
					if (rotate_index == 4)  // 회전 횟수 mod4 처리하는 과정
					{
						rotate_index = 0;
					}
					// y--;
					make_block(x, y);
				}
			}
			else if (key == 's')
			{
				int count_overlap = overlap_check(x, y + 1);
				if (count_overlap == 0)
				{
					delete_block(x, y);
					y++;
					make_block(x, y);
				}

				/*else
				{
					setcolor(4, 0);
					for (int j = 0; j < 4; j++)
					{
						for (int i = 0; i < 4; i++)
						{
							if (block[rotate_index][j][i] == 1 && background[j + y][i + x] == 1)
							{

								gotoxy(i + x, j + y);
								printf("*");
							}
						}
					}

					Sleep(200);

					setcolor(7, 0);
					for (int j = 0; j < 4; j++)
					{
						for (int i = 0; i < 4; i++)
						{
							if (block[rotate_index][j][i] == 1 && background[j + y][i + x] == 1)
							{

								gotoxy(i + x, j + y);
								printf("*");
							}
						}
					}
				}*/
			}
			else if (key == 'a')
			{
				int count_overlap = overlap_check(x - 1, y + 1);
				if (count_overlap == 0)
				{
					delete_block(x, y);
					x--;
					make_block(x, y);
				}
			}
			else if (key == 'd')
			{
				int count_overlap = overlap_check(x + 1, y + 1);
				if (count_overlap == 0)
				{
					delete_block(x, y);
					x++;
					make_block(x, y);
				}
			}
		}
		count++;
		Sleep(10);


		bool game_over = false;
		for (int i = 0; i < n-2; i++)
		{
			if (background[1][i + 1] != 0)
			{
				game_over = true;
				break;
			}
		}

		if (game_over == true)
		{
			printf("\nGame Over!\n");
			break;
		}

	}
}





