#include<stdio.h>
#include<Windows.h>  // gotoxy
#include<conio.h>  // kbhit, getch
#include<time.h>
#include<stdlib.h>

void func()
{
	char c = 5;
	char a = 4;

	printf("%d\n", a);
}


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





int x = 3;
int y = 0;
int count = 0;
int rotate_index = 0;




// 내려올 블럭 지정
//char block[4][4] = {
//	{0,0,0,0},
//	{0,1,0,0},
//	{0,1,1,1},
//	{0,0,0,0}
//};



// 블럭의 회전 배열 지정
char block[4][4][4] = 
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
};


// 배경 지정
char background[12][12] = {
	{1,1,1,1,1,1,1,1,1,1,1,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,0,0,0,0,0,0,0,0,0,0,1},
	{1,1,1,1,0,0,0,1,1,1,1,1},
	{1,1,1,1,1,0,1,1,1,1,1,1},
	{1,1,1,1,1,0,1,1,1,1,1,1},
	{1,1,1,1,1,1,1,1,1,1,1,1},
};



// 블럭이 내리기1: 원래의 블럭 지우는 함수
void delete_block(int xx, int yy)
{
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[rotate_index][j][i] == 1)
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
			if (block[rotate_index][j][i] == 1)
			{
				gotoxy(i + xx, j + yy);
				printf("*");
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

// 배경 만들기
void make_background()
{
	for (int j = 0; j < 12; j++)
	{
		for (int i = 0; i < 12; i++)
		{
			if (background[j][i] == 1)

			{
				gotoxy(i, j);
				printf("*");
			}
			else
			{
				gotoxy(i, j);
				printf("-");
			}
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
			if (block[rotate_index][j][i] == 1 && background[j + yy][i + xx] == 1)
			{
				/*setcolor(4, 0);
				gotoxy(i + 1 + xx, j + 1 + yy);
				printf("*");
				setcolor(7, 0);*/

				count_overlap++;
			}
		}
	}

	gotoxy(0, 13);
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
			if (block[rotate_index_local][j][i] == 1 && background[j + yy][i + xx] == 1)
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
 




// 블럭이 내려오면서 배경과 겹쳐서 멈춘 후, 그 멈춘 블럭을 배경에 포함시키는 함수
void insert_block()
{
	for (int j = 0; j < 4; j++)
	{
		for (int i = 0; i < 4; i++)
		{
			if (block[0][j][i] == 1)
			{
				background[j + y][i + x] = 1;
			}
		}
	}
}


// 배경 옆에 블럭이 내려오면서 바닥에 내려온 블럭이 배경에 삽입되는 과정을 보여주기 위해 배경을 복사해서 1,0 값으로 보여주는 함수. ( 굳이?? )
void make_background_value()
{
	for (int j = 0; j < 12; j++)
	{
		for (int i = 0; i < 12; i++)
		{
			if (j != 0 && j != 11 && i != 0 && i != 11)
			{
				setcolor(4, 0);
			}
			else
			{
				setcolor(7, 0);
			}
			if (background[j][i] == 1)
			{
				gotoxy(i + 14, j);
				printf("1");
				setcolor(7, 0);
			}
			else
			{	
				gotoxy(i+14, j);
				setcolor(7, 0);
				printf("0");
			}
		}
	}
 }


// 각 행에서 양끝을 제외한 1번부터 10번까지의 열에 해당하는 원소가 모두 1인지 확인하고, 모두 1이면 그 행의 번호를 반환하는 함수. ( line_check2() )
int line_check()
{
	int count_block = 0;
	int line_number;
	for (int j = 10; j > 0; j--)
	{
		for (int i = 0; i < 10; i++)  // i=1; i<11로 해도 되는데, i=0;i<10이 포문이 10번 돌아감을 알 수 있어서 후자를 더 선호
		{
			if (background[j][i + 1] == 1)
			{
				count_block++;
			}
		}

		if (count_block == 10)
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
	for (int j = 10; j > 0; j--)
	{
		for (int i = 0; i < 10; i++)  // i=1; i<11로 해도 되는데, i=0;i<10이 포문이 10번 돌아감을 알 수 있어서 후자를 더 선호
		{
			if (background[j][i + 1] == 1)
			{
				count_block++;
			}
		}
		if (count_block == 10)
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




void main()
{
	make_background();
	make_background_value();

	while (1)
	{
		if (count == 50)
		{
			count = 0;

			int count_overlap = overlap_check(x, y);
			if (count_overlap == 0)
			{
				delete_block(x, y);
				y++;
				make_block(x, y);
			}

			else
			{	
				srand(time(NULL));
				rotate_index = rand() % 3;
				insert_block();
				make_background_value();
				


				while (1)
				{
					int count_block = line_check();
					int line_number = line_check2();
					if (count_block == 10)
					{
						for (int j = line_number; j > 1; j--)
						{
							for (int i = 0; i < 10; i++)
							{
								background[j][i + 1] = background[j - 1][i + 1];
							}
						}
					}

					if (count_block != 10)
					{
						break;
					}
					make_background();
					make_background_value();

					
				}
				
				x = 3;
				y = 0; // 블럭이 배경의 마지막 줄에 닿아 고정된 후, 새로운 블럭이 다시 내려오기 위해 x, y를 초기화
			}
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
				int count_overlap = overlap_check(x, y+1);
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
				int count_overlap = overlap_check(x-1, y + 1);
				if (count_overlap == 0)
				{
					delete_block(x, y);
					x--;
					make_block(x, y);
				}
			}
			else if (key == 'd')
			{
				int count_overlap = overlap_check(x+1, y + 1);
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

		/*if (x == 7 or y == 7)
		{
			break;
		}*/

	

		bool game_over = false;
		for (int i = 0; i < 10; i++)
		{
			if (background[1][i + 1] == 1)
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





