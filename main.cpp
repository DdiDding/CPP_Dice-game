#include <stdio.h>
#include <conio.h>
#include <windows.h>
#include <stdlib.h> //srand,rand,exit땜에
#include <time.h>

//alt + shift 세로줄 드래그 가능 단축키 까먹지말장
//화면은 실제  가로 3~55 부터 세로 2~20까지
#define MAP_WIDTH 55
#define MAP_HEIGHT 20
#define MAP_X 3
#define MAP_Y 2



bool title(); // 게임타이틀 화면
int kb(int kb_result); // 키보드 입력 받는 함수
void gotoxy(int x, int y);//x,y 위치로 s를 출력하는 함수 //순서가 굉장히 중요하다 커서가 마지막 출력된 부분을 마지막으로 생각하기떄문에 그런듯
void draw_map(); //게임 테두리 그리는 함수
void game(); // 게임 화면 반환값 true면 다시시작 false면 메인메뉴 ㄱㄱ
bool f_heart(int many);//목숨 계산 및 출력  true면 살아있는거 false면 죽은거
void draw_line(); // 게임화면중 선 긋기
void setColor(unsigned short text); //텍스트 색상 16인가 넘어가면 배경색으로 바뀌는듯 
void dice(int dice_num);//주사위 출력
int input_num();//사용자 숫자 입력
void score(int num);
void f_high_score(int score); //하이스코어 계산 함수



int  high_score = 0; //하이스코어 전역변수로 title이랑 game 같이 사용


int main() {

	bool game_menu = true;
	bool game_in_menu = true;
	
	while (1) {
		system("cls");
		game_menu = title();

		if (game_menu == true) {
			game();
		}
		else exit(0);
	}

	return 0;
}

//화면은 실제  가로 3~55 부터 세로 2~20까지
bool title() {


	gotoxy(MAP_WIDTH/2-10, 5);
	printf("〓〓〓〓〓〓〓〓〓〓〓〓");

	gotoxy(24, 7);
	printf("GUESS DICE");

	gotoxy(MAP_WIDTH / 2 - 10, 9);
	printf("〓〓〓〓〓〓〓〓〓〓〓〓");

	gotoxy(MAP_WIDTH / 2 - 3, 13);
	printf("게임 시작");

	gotoxy(MAP_WIDTH / 2 - 3, 15);
	printf("게임 종료");

	gotoxy(MAP_WIDTH / 2 - 7, 19);
	printf("HIGH - SCORE : %d",high_score);
	
	gotoxy(MAP_WIDTH / 2 - 6, 13);
	printf("▶");
	

	draw_map();

	int kb_result = 1;

	
	while (kb_result == 1 || kb_result == 2) {
		kb_result = kb(kb_result);

		if (kb_result == 1) {
			gotoxy(MAP_WIDTH / 2 - 6, 13);
			printf("▶");
			gotoxy(MAP_WIDTH / 2 - 6, 15);
			printf("  ");
		}
		else if (kb_result == 2) {
			gotoxy(MAP_WIDTH / 2 - 6, 13);
			printf("  ");
			gotoxy(MAP_WIDTH / 2 - 6, 15);
			printf("▶");
		}
	}

	if (kb_result == 3) {
		return true;
	}
	else if (kb_result == 4) {
		gotoxy(0, 22); //게임 종료시
		return false;
	}
}

int kb(int kb_result) { //1,2반환시 계속 입력 3반환시 게임시작 4반환시 게임종료

	int key;

	key = _getch(); //키보드의 아스키값은 224 후에 다음 x 로 확장문자임

	if (key == 224) {

		key = _getch();

		switch (key) {
		case 72:
			//printf("위방향키\n");
			kb_result = 1;
			
			return 1;
			break;
			/*case 75:
				printf("왼쪽방향키\n");
				break;*/
				/*case 77:
					printf("오른쪽방향키\n");
					break;*/
		case 80:
			//printf("아래방향키\n");
			kb_result = 2;
			
			return 2;
			break;
		}
		return 0;
	}else if(key == 13){ //엔터 입력시

		if (kb_result == 1) {
			
			return 3;
		}
		else if (kb_result == 2) {
		
			return 4;
		}
	}
	else return kb_result;
}

void gotoxy(int x, int y) {  
	COORD pos; //좌표값을 저장하는 구조체?? 구조체 공부해보기
	pos.X = x;
	pos.Y = y;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void draw_map(void) { //맵 테두리 그리는 함수  보니까 순서도 중요했다.. 바닥을 마지막에 깔아야함
	int i;

	gotoxy(MAP_X, MAP_Y);

	printf("┌");
	for (i = MAP_X+1 ;i < MAP_WIDTH-1;i++) {
		printf("━");
	}
	printf("┐");


	for (i = MAP_Y+1;i < MAP_HEIGHT;i++) {
		gotoxy(MAP_X, i);
		printf("│");
		gotoxy(MAP_WIDTH-1, i);
		printf("│");

	}

	gotoxy(MAP_X, MAP_HEIGHT);

	printf("└");
	for (i = MAP_X+1;i < MAP_WIDTH-1;i++) {
		printf("━");
	}
	printf("┘ ");
	/*gotoxy(MAP_WIDTH, MAP_Y);

	for (i = (MAP_Y + 1);i < MAP_HEIGHT;i++) {
		printf("■");
	}*/
}

void game() {

	do{
		setColor(7); //흰색 지정
		system("cls");
		draw_map();
		draw_line();

		int heart = 3;
		int dice_num = 0; //컴퓨터가 돌린 숫자
		int player_num = 0;//플레이어의 선택 숫자
		bool game_over = false;
		int score_num = 0;

		//초기값 출력은 한번만 하면되서 do밖으로 뺌
		game_over = f_heart(heart);
		score(score_num);

		do{

			dice(0);

			gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
			printf("                                     ");

			setColor(6);
			gotoxy(MAP_X + 4, 15); // 컴퓨터 텍스트
			printf("컴퓨터가 주사위를 돌립니다.");
			Sleep(500);
			printf(" .");
			Sleep(500);
			printf(" .");
			Sleep(500);
			printf(" .");
			Sleep(500);

			srand(time(NULL));
			dice_num = (rand() % 6) + 1;

		

			gotoxy(MAP_X + 4, 15); // 컴퓨터 텍스트
			printf("주사위 번호를 맞춰주세요.!       ");
		
			player_num = input_num();

			dice(dice_num);

			//맞췄다면
			if (player_num == dice_num) {
				gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
				printf("                                     ");
			
				score_num++;
				f_high_score(score_num);
				score(score_num);

				gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
				setColor(3);
				printf("               맞추셨습니다!");
			}
			else {
				gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
				printf("                                     ");
			
				heart--;//생명 감소
				game_over = f_heart(heart);

				gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
				setColor(3);
				printf("               틀리셨습니다!");
			}

			Sleep(2000);
		


		}while (game_over);

		f_high_score(score_num);

		setColor(4);
		gotoxy(MAP_X + 4, 15); // 컴퓨터 텍스트
		printf("                                     ");
		gotoxy(MAP_X + 4, 15); // 컴퓨터 텍스트
		printf("                 Game Over");
		setColor(7);
		gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
		printf("                 다시 시작");
		gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
		printf("                                     ");
		setColor(8); //회색
		gotoxy(MAP_X + 4, 19); // 플레이어 텍스트
		printf("                 메인 메뉴");

		gotoxy(MAP_X + 19, 17); // 플레이어 텍스트
		printf("▶");

		int kb_result = 1;


		while (kb_result == 1 || kb_result == 2) {
			kb_result = kb(kb_result);

			if (kb_result == 1) {

				setColor(7);
				gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
				printf("                                     ");
				gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
				printf("                 다시 시작");

				gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
				printf("              ▶");

				setColor(8); //회색
				gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
				printf("                                     ");
				gotoxy(MAP_X + 4, 19); // 플레이어 텍스트
				printf("                 메인 메뉴");

			
			
				gotoxy(MAP_X + 4, 19); // 플레이어 텍스트
				printf("                 ");
			}
			else if (kb_result == 2) {

				setColor(8);
				gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
				printf("                                     ");
				gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
				printf("                 다시 시작");
				setColor(7);
				gotoxy(MAP_X + 4, 19); // 플레이어 텍스트
				printf("                                     ");
				gotoxy(MAP_X + 4, 19); // 플레이어 텍스트
				printf("                 메인 메뉴");

				gotoxy(MAP_X + 4, 17); // 플레이어 텍스트
				printf("                 ");

				gotoxy(MAP_X + 4, 19); // 플레이어 텍스트
				printf("              ▶");
			}
		}

		if (kb_result == 3) { //다시시작하기 
		
		}
		else if (kb_result == 4) { //메인메뉴로
			break;
		}
	}while (1);
}

bool f_heart(int many) {

	setColor(12);
	gotoxy(MAP_X + 4, MAP_Y + 2);

	switch (many) {
		case 3:
			printf("Life : ♥  ♥  ♥ ");
			break;
		case 2:
			printf("Life : ♥  ♥         ");
			break;
		case 1:
			printf("Life : ♥            ");
			break;
		case 0:
			printf("Life :              ");
			return false;
	}
	return true;
}

void draw_line() {
	gotoxy(MAP_X + 2, 14); // 컴퓨터 텍스트 라인

	for (int i = MAP_X + 1;i < MAP_WIDTH - 3;i++) {
		printf("━");
	}

	gotoxy(MAP_X+2, 16);//사용자 인터페이스 라인

	for (int i = MAP_X + 1;i < MAP_WIDTH - 3;i++) {
		printf("━");
	}
}

void setColor(unsigned short text) { //7이 하얀색임 
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), text);
}

void dice(int dice_num) { //숫자 받고 그에따라 주사위 이미지 출력
	setColor(7); //흰색 지정

	gotoxy((MAP_WIDTH / 2) - 6, MAP_Y + 3);
	printf("┌━━━━━━━━━━━━━┐");

	for (int i = 4; i <= 9; i++) {
		gotoxy((MAP_WIDTH / 2) - 6, MAP_Y + i);
		printf("│");

		gotoxy((MAP_WIDTH / 2) + 8, MAP_Y + i);
		printf("│");
	}

	gotoxy((MAP_WIDTH / 2) - 6, MAP_Y + 10);
	printf("└━━━━━━━━━━━━━┘");

	if (dice_num == 0) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("     ____    ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("    | __ \\  ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("        ) |  ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("       / /   ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("      |_|    ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("      (_)    ");
	}
	else if (dice_num == 1) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("      ●     ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("            ");
	}
	else if (dice_num == 2) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("            ");
	}
	else if (dice_num == 3) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("      ●     ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("      ●     ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("      ●     ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("            ");
	}
	else if (dice_num == 4) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("            ");
	}
	else if (dice_num == 5) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("      ●     ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("            ");
	}
	else if (dice_num == 6) {
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 4);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 5);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 6);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 7);
		printf("            ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 8);
		printf("  ●      ● ");
		gotoxy((MAP_WIDTH / 2) - 5, MAP_Y + 9);
		printf("            ");
	}
	
}

int input_num() {

	int num = 0;

	while (1) {
		setColor(3);
		gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
		printf("                                    ");
		gotoxy(MAP_X + 4, 18); // 플레이어 텍스트
		printf("                 입력 : ");
		scanf_s("%d", &num);
		if (1 <= num && num <= 6) {
			gotoxy(MAP_X + 4, 19); // 안내문 텍스트
			printf("                                      ");//안내문 지우기
			break;
		}
		else {
			setColor(4);
			gotoxy(MAP_X + 4, 19); // 안내문 텍스트
			printf("       1 ~ 6까지 만 입력 가능합니다.");
			while (getchar() != '\n');
		}
	}

	return num;
}

void score(int num) {
	setColor(7);
	gotoxy(MAP_X + 38, MAP_Y + 1);
	printf("BEST  : %d", high_score);
	gotoxy(MAP_X + 38, MAP_Y + 2);
	printf("SCORE : %d", num);
}

void f_high_score(int score) {
	if (high_score < score) {
		high_score = score;
	}
}