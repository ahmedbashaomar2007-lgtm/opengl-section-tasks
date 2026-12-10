#include <graphics.h>
#include <iostream>
#include <queue>
#include <windows.h>
#include <time.h>
#include <stdio.h>

#pragma comment(lib, "winmm.lib")

using namespace std;

// إضافة SAND_WALL للطوب الرملي القابل للكسر
const int EMPTY = 0, SNAKE = 1, APPLE = 2, WALL = 3, SAND_WALL = 4;
int board[35][35];
int score = 0;
int currentRound = 1;
int speedThreshold = 15;

struct Location { int r, c; };
queue<Location> snakeQueue;
enum Direction { UP, DOWN, LEFT, RIGHT } currentDir = RIGHT, nextDir = RIGHT;
bool gameOver = false;

bool bulletActive = false;
Location bulletLoc;
Direction bulletDir;

void updateScoreDisplay() {
    setfillstyle(SOLID_FILL, BLACK);
    bar(0, 630, 630, 670);
    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    char scoreText[50];
    sprintf(scoreText, "Score: %d   |   Round: %d", score, currentRound);
    outtextxy(20, 640, scoreText);
}

// رسم الطوب الأحمر العادي (غير قابل للكسر)
void drawWall(int r, int c) {
    int x = c * 18, y = r * 18;
    setfillstyle(SOLID_FILL, RED);
    bar(x, y, x + 18, y + 18);
    setcolor(BLACK);
    line(x, y + 9, x + 18, y + 9);
    line(x + 9, y, x + 9, y + 9);
    line(x, y + 18, x + 18, y + 18);
    line(x + 18, y, x + 18, y + 18);
}

// رسم الطوب الرملي القابل للكسر
void drawSandWall(int r, int c) {
    int x = c * 18, y = r * 18;
    setfillstyle(SOLID_FILL, YELLOW); // لونه أصفر لتمييزه
    bar(x, y, x + 18, y + 18);
    setcolor(BLACK);
    line(x, y + 9, x + 18, y + 9);
    line(x + 9, y, x + 9, y + 9);
    line(x, y + 18, x + 18, y + 18);
    line(x + 18, y, x + 18, y + 18);
}

void drawEmpty(int r, int c) {
    int x = c * 18, y = r * 18;
    setfillstyle(SOLID_FILL, BLACK);
    bar(x, y, x + 18, y + 18);
}

void drawSnake(int r, int c) {
    int x = c * 18, y = r * 18;
    setfillstyle(SOLID_FILL, GREEN);
    bar(x + 1, y + 1, x + 17, y + 17);
}

void drawApple(int r, int c) {
    int x = c * 18, y = r * 18;
    drawEmpty(r, c);
    readimagefile("apple.jpg", x, y, x + 18, y + 18);
}

void drawBullet(int r, int c) {
    int x = c * 18, y = r * 18;
    readimagefile("fire.jpg", x, y, x + 18, y + 18);
}

void setWall(int r, int c) {
    board[r][c] = WALL;
    drawWall(r, c);
}

void setSandWall(int r, int c) {
    board[r][c] = SAND_WALL;
    drawSandWall(r, c);
}

void buildTheDarkKnightUI() {
    for(int i = 0; i < 35; i++){
        board[0][i] = board[34][i] = board[i][0] = board[i][34] = WALL;
    }
    board[5][2]=board[5][3]=board[5][4]=WALL; board[6][3]=board[7][3]=board[8][3]=board[9][3]=WALL;
    board[5][6]=board[9][6]=board[5][8]=board[9][8]=board[6][6]=board[7][6]=board[8][6]=board[6][8]=board[7][8]=board[8][8]=board[7][7]=WALL;
    board[5][10]=board[6][10]=board[7][10]=board[8][10]=board[9][10]=WALL; board[5][11]=board[5][12]=board[7][11]=board[9][11]=board[9][12]=WALL;
    for(int i=5; i<=9; i++) board[i][15]=WALL; board[5][16]=board[9][16]=board[6][17]=board[7][17]=board[8][17]=WALL;
    for(int i=6; i<=9; i++) { board[i][19]=WALL; board[i][21]=WALL; } board[5][20]=board[7][20]=WALL;
    for(int i=5; i<=9; i++) board[i][23]=WALL; board[5][24]=board[7][24]=board[6][25]=board[8][25]=board[9][25]=WALL;
    for(int i=5; i<=9; i++) board[i][27]=WALL; board[7][28]=board[5][29]=board[6][29]=board[8][29]=board[9][29]=WALL;
    for(int i=12; i<=16; i++) board[i][5]=WALL; board[14][6]=board[12][7]=board[13][7]=board[15][7]=board[16][7]=WALL;
    for(int i=12; i<=16; i++) { board[i][9]=WALL; board[i][12]=WALL; } board[13][10]=board[14][11]=WALL;
    board[12][14]=board[12][15]=board[12][16]=board[16][14]=board[16][15]=board[16][16]=WALL; for(int i=13; i<=15; i++) board[i][15]=WALL;
    for(int i=12; i<=16; i++) board[i][18]=WALL; board[12][19]=board[12][20]=board[16][19]=board[16][20]=board[14][20]=board[15][20]=WALL;
    for(int i=12; i<=16; i++) { board[i][22]=WALL; board[i][24]=WALL; } board[14][23]=WALL;
    board[12][26]=board[12][27]=board[12][28]=WALL; for(int i=13; i<=16; i++) board[i][27]=WALL;
}

void startLevel(int round) {
    for(int i=0; i<35; i++) for(int j=0; j<35; j++) { board[i][j] = EMPTY; drawEmpty(i,j); }
    setfillstyle(SOLID_FILL, BLACK); bar(0, 480, 630, 550);

    for(int i=8; i<=12; i++) setWall(i,4); setWall(8,5); setWall(8,6); setWall(9,6); setWall(10,5); setWall(10,6); setWall(11,6); setWall(12,6);
    for(int i=8; i<=12; i++) { setWall(i,8); setWall(i,10); } setWall(8,9); setWall(12,9);
    for(int i=8; i<=12; i++) { setWall(i,12); setWall(i,14); } setWall(12,13);
    for(int i=8; i<=12; i++) { setWall(i,16); setWall(i,19); } setWall(9,17); setWall(10,18);
    for(int i=8; i<=12; i++) setWall(i,21); setWall(8,22); setWall(8,23); setWall(9,24); setWall(10,24); setWall(11,24); setWall(12,22); setWall(12,23);

    if(round == 1) {
        for(int i=16; i<=20; i++) setWall(i,15); setWall(16,14);
        PlaySound(TEXT("round-one.wav"), NULL, SND_ASYNC | SND_FILENAME);
        speedThreshold = 15;
    }
    else if(round == 2) {
        setWall(16,14); setWall(16,15); setWall(16,16); setWall(17,16); setWall(18,14); setWall(18,15); setWall(18,16); setWall(19,14); setWall(20,14); setWall(20,15); setWall(20,16);
        PlaySound(TEXT("round-2.wav"), NULL, SND_ASYNC | SND_FILENAME);
        speedThreshold = 12;
    }
    else if(round == 3) {
        PlaySound(TEXT("round-3.wav"), NULL, SND_ASYNC | SND_FILENAME);
        speedThreshold = 8;
    }

    setcolor(GREEN); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
    outtextxy(70, 500, (char*)"PRESS [SPACE] TO START ROUND");

    delay(1000);
    while(!(GetAsyncKeyState(VK_SPACE) & 0x8000)) delay(10);

    setfillstyle(SOLID_FILL, BLACK); bar(0, 480, 630, 550);
    for(int i=0; i<35; i++) for(int j=0; j<35; j++) { board[i][j] = EMPTY; drawEmpty(i,j); }

    for(int i=0; i<35; i++){ setWall(0,i); setWall(34,i); setWall(i,0); setWall(i,34); }

    if(round >= 2 && round < 3) {
        for(int i=10; i<=24; i++) if(i < 15 || i > 19) { setWall(i, 10); setWall(i, 24); }
    }

    // تقسيم الشاشة في المستوى الثالث لمربعات (غرف) باستخدام نوعي الطوب
    if(round >= 3) {
        for(int i = 1; i < 34; i++) {
            // نترك مساراً ليمر منه الثعبان بأمان
            if (i != 25 && i != 24 && i != 26) {
                // مزيج من الطوب الرملي والأحمر في الخطوط
                if (i % 3 == 0) {
                    setWall(11, i); setWall(22, i); // طوب أحمر صلب
                    setWall(i, 11); setWall(i, 22);
                } else {
                    setSandWall(11, i); setSandWall(22, i); // طوب رملي ينكسر
                    setSandWall(i, 11); setSandWall(i, 22);
                }
            }
        }
        // تنظيف منطقة بداية الثعبان لتجنب الاصطدام الفوري
        for(int c = 14; c <= 18; c++) {
            board[25][c] = EMPTY; drawEmpty(25, c);
        }
    }

    while(!snakeQueue.empty()) snakeQueue.pop();
    Location s1 = {25, 15}, s2 = {25, 16}, s3 = {25, 17};
    snakeQueue.push(s1); board[s1.r][s1.c] = SNAKE; drawSnake(s1.r, s1.c);
    snakeQueue.push(s2); board[s2.r][s2.c] = SNAKE; drawSnake(s2.r, s2.c);
    snakeQueue.push(s3); board[s3.r][s3.c] = SNAKE; drawSnake(s3.r, s3.c);
    currentDir = RIGHT; nextDir = RIGHT;
    bulletActive = false;

    int r, c;
    while(true){ r = rand()%33+1; c = rand()%33+1; if(board[r][c] == EMPTY) { board[r][c] = APPLE; drawApple(r, c); break; } }
    updateScoreDisplay();
}

void updateBullet() {
    if (!bulletActive) return;
    if (board[bulletLoc.r][bulletLoc.c] == EMPTY) drawEmpty(bulletLoc.r, bulletLoc.c);
    if (bulletDir == UP) bulletLoc.r--; else if (bulletDir == DOWN) bulletLoc.r++; else if (bulletDir == LEFT) bulletLoc.c--; else if (bulletDir == RIGHT) bulletLoc.c++;

    if (board[bulletLoc.r][bulletLoc.c] == WALL) {
        // طوب أحمر صلب لا ينكسر، تختفي الرصاصة فقط
        bulletActive = false;
    } else if (board[bulletLoc.r][bulletLoc.c] == SAND_WALL) {
        // طوب رملي قابل للكسر، يتم إخفاؤه وتختفي الرصاصة
        board[bulletLoc.r][bulletLoc.c] = EMPTY; drawEmpty(bulletLoc.r, bulletLoc.c);
        bulletActive = false;
    } else if (board[bulletLoc.r][bulletLoc.c] == APPLE) {
        bulletActive = false; score += 5;
        updateScoreDisplay();
        PlaySound(TEXT("bite.wav"), NULL, SND_ASYNC | SND_FILENAME);
        board[bulletLoc.r][bulletLoc.c] = EMPTY; drawEmpty(bulletLoc.r, bulletLoc.c);
        int r, c; while(true){ r=rand()%33+1; c=rand()%33+1; if(board[r][c]==EMPTY) {board[r][c]=APPLE; drawApple(r,c); break;}}
    } else drawBullet(bulletLoc.r, bulletLoc.c);
}

void handleInput() {
    if (GetAsyncKeyState(VK_UP) && currentDir != DOWN) nextDir = UP;
    else if (GetAsyncKeyState(VK_DOWN) && currentDir != UP) nextDir = DOWN;
    else if (GetAsyncKeyState(VK_LEFT) && currentDir != RIGHT) nextDir = LEFT;
    else if (GetAsyncKeyState(VK_RIGHT) && currentDir != LEFT) nextDir = RIGHT;
    if (GetAsyncKeyState('Z') & 0x8000 && !bulletActive) {
        bulletActive = true; bulletLoc = snakeQueue.back(); bulletDir = currentDir;
        PlaySound(TEXT("fire_sound.wav"), NULL, SND_ASYNC | SND_FILENAME);
    }
}

int main() {
    initwindow(630, 670, "Snake Game - The Dark Knight");

    buildTheDarkKnightUI();
    for (int r=0; r<35; r++) for (int c=0; c<35; c++) if (board[r][c] == WALL) drawWall(r, c);
    setcolor(WHITE); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 5); outtextxy(140, 20, (char*)"SNAKE GAME");
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2); outtextxy(120, 350, (char*)"Created by: Ahmed Omar Mohamed Elsaghir");
    setcolor(GREEN); settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3); outtextxy(60, 500, (char*)"PRESS [SPACE] TO START THE GAME");
    while(!(GetAsyncKeyState(VK_SPACE) & 0x8000)) delay(10);

    srand(time(0));

    startLevel(1);

    while (!gameOver) {
        handleInput(); updateBullet();

        if (score >= 30 && currentRound == 1) {
            currentRound = 2; startLevel(2); continue;
        }
        if (score >= 60 && currentRound == 2) {
            currentRound = 3; startLevel(3); continue;
        }

        static int st=0; if (++st >= speedThreshold) {
            currentDir = nextDir; Location head = snakeQueue.back(), nH = head;
            if (currentDir == UP) nH.r--; else if (currentDir == DOWN) nH.r++; else if (currentDir == LEFT) nH.c--; else if (currentDir == RIGHT) nH.c++;

            // إضافة الطوب الرملي للعوائق التي تقتل الثعبان
            if (board[nH.r][nH.c] == WALL || board[nH.r][nH.c] == SAND_WALL || board[nH.r][nH.c] == SNAKE) gameOver = true;
            else {
                bool ate = (board[nH.r][nH.c] == APPLE);
                snakeQueue.push(nH); board[nH.r][nH.c] = SNAKE; drawSnake(nH.r, nH.c);
                if (ate) {
                    score += 10; updateScoreDisplay(); PlaySound(TEXT("bite.wav"), NULL, SND_ASYNC | SND_FILENAME);
                    int r, c; while(true){ r=rand()%33+1; c=rand()%33+1; if(board[r][c]==EMPTY){board[r][c]=APPLE; drawApple(r,c); break;}}
                }
                else { Location t = snakeQueue.front(); snakeQueue.pop(); board[t.r][t.c] = EMPTY; drawEmpty(t.r, t.c); }
            }
            st = 0;
        }
        delay(10);
    }

    setcolor(RED);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 6);
    outtextxy(140, 280, (char*)"GAME OVER");

    PlaySound(TEXT("game over mario.wav"), NULL, SND_SYNC | SND_FILENAME);
    PlaySound(TEXT("HAHA.wav"), NULL, SND_ASYNC | SND_FILENAME);

    setcolor(WHITE);
    settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 2);
    outtextxy(180, 360, (char*)"Press [SPACE] to Exit");

    delay(500);

    while(true) {
        if (GetAsyncKeyState(VK_SPACE) & 0x8000) break;
        delay(50);
    }

    closegraph();
    return 0;
}
