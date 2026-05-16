#include<iostream>
#include<windows.h>
#include<conio.h>
#include<cstdlib>
#include<ctime>
using namespace std;

// ============================================================
// LAYOUT CONSTANTS
// Each cell: 4 wide, 3 tall
// Board: 10x10 cells = 40 cols wide, 30 rows tall (rows 0-29)
// Sidebar: starts at col 42
// ============================================================
#define CELL_W    4
#define CELL_H    3
#define BOARD_COLS 10
#define BOARD_ROWS 10
#define SIDE_COL   42

int p1 = 0, p2 = 0;
int time1 = 0, time2 = 0;

// ============================================================
// CURSOR HELPERS
// ============================================================
void gotoRC(int r, int c)
{
    COORD pos; pos.X = c; pos.Y = r;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

void hideCursor()
{
    CONSOLE_CURSOR_INFO ci; ci.dwSize = 1; ci.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}

void wait(int ms) { Sleep(ms); }

// ============================================================
// DRAW ONE CELL  (box-drawing characters)
// ============================================================
void drawCell(int boardRow, int boardCol)
{
    int r = boardRow * CELL_H;
    int c = boardCol * CELL_W;

    gotoRC(r,   c);     cout << (char)218;
    for(int i=1;i<CELL_W-1;i++) cout << (char)196;
    cout << (char)191;

    gotoRC(r+1, c);     cout << (char)179;
    gotoRC(r+1, c+CELL_W-1); cout << (char)179;

    gotoRC(r+2, c);     cout << (char)192;
    for(int i=1;i<CELL_W-1;i++) cout << (char)196;
    cout << (char)217;
}

void print_board()
{
    for(int r=0;r<BOARD_ROWS;r++)
        for(int c=0;c<BOARD_COLS;c++)
            drawCell(r,c);
}

// ============================================================
// CELL NUMBER  (boardRow 0 = top = 91-100)
// ============================================================
int getCellNum(int boardRow, int boardCol)
{
    int fromBottom = BOARD_ROWS - 1 - boardRow;
    int base = fromBottom * 10 + 1;
    if(fromBottom % 2 == 0)
        return base + boardCol;
    else
        return base + (9 - boardCol);
}

void print_numbers()
{
    for(int r=0;r<BOARD_ROWS;r++)
        for(int c=0;c<BOARD_COLS;c++)
        {
            int num = getCellNum(r,c);
            gotoRC(r*CELL_H + 1, c*CELL_W + 1);
            if(num < 10) cout << ' ' << num;
            else         cout << num;
        }
}

// ============================================================
// POSITION -> SCREEN CENTER
// ============================================================
void posToScreen(int pos, int &sr, int &sc)
{
    for(int r=0;r<BOARD_ROWS;r++)
        for(int c=0;c<BOARD_COLS;c++)
            if(getCellNum(r,c)==pos)
            { sr = r*CELL_H+1; sc = c*CELL_W+1; return; }
}

void drawPlayer(int pos, char token, bool erase=false)
{
    if(pos<=0) return;
    int r,c; posToScreen(pos,r,c);

    if(erase)
    {
        // Restore the number so cell looks clean again
        gotoRC(r, c);
        if(pos < 10) cout << ' ' << pos;
        else         cout << pos;
        gotoRC(r, c+2); cout << ' '; // clear p2 spot too
    }
    else
    {
        // p1 token goes at col+1, p2 at col+2 (number still partly visible)
        if(token=='$') { gotoRC(r, c);   cout << '$'; }
        else            { gotoRC(r, c+2); cout << '&'; }
    }
}

// ============================================================
// SNAKES & LADDERS
// ============================================================
int applySnakeLadder(int pos)
{
    if(pos==4)  return 14; if(pos==9)  return 31;
    if(pos==20) return 38; if(pos==28) return 84;
    if(pos==40) return 59; if(pos==51) return 67;
    if(pos==63) return 81; if(pos==71) return 91;

    if(pos==17) return 7;  if(pos==54) return 34;
    if(pos==62) return 19; if(pos==64) return 60;
    if(pos==87) return 24; if(pos==93) return 73;
    if(pos==95) return 75; if(pos==99) return 78;
    return pos;
}

// ============================================================
// SIDEBAR
// ============================================================
void drawSidebar()
{
    gotoRC(0,  SIDE_COL); cout << "==== SNAKE & LADDER ====";
    gotoRC(1,  SIDE_COL); cout << "  Player 1  =  $       ";
    gotoRC(2,  SIDE_COL); cout << "  Player 2  =  &       ";
    gotoRC(3,  SIDE_COL); cout << "------------------------";

    gotoRC(4,  SIDE_COL); cout << " LADDERS (go up):      ";
    gotoRC(5,  SIDE_COL); cout << "  4->14   9->31  20->38";
    gotoRC(6,  SIDE_COL); cout << " 28->84  40->59  51->67";
    gotoRC(7,  SIDE_COL); cout << " 63->81  71->91        ";
    gotoRC(8,  SIDE_COL); cout << "------------------------";

    gotoRC(9,  SIDE_COL); cout << " SNAKES (go down):     ";
    gotoRC(10, SIDE_COL); cout << " 17-> 7  54->34  62->19";
    gotoRC(11, SIDE_COL); cout << " 64->60  87->24  93->73";
    gotoRC(12, SIDE_COL); cout << " 95->75  99->78        ";
    gotoRC(13, SIDE_COL); cout << "------------------------";

    gotoRC(14, SIDE_COL); cout << " Press ANY KEY to roll ";
    gotoRC(15, SIDE_COL); cout << "------------------------";

    gotoRC(16, SIDE_COL); cout << " P1 Dice:  [ ]         ";
    gotoRC(17, SIDE_COL); cout << " P2 Dice:  [ ]         ";
    gotoRC(18, SIDE_COL); cout << "------------------------";

    gotoRC(19, SIDE_COL); cout << " P1 pos:  ---          ";
    gotoRC(20, SIDE_COL); cout << " P2 pos:  ---          ";
    gotoRC(21, SIDE_COL); cout << "------------------------";

    gotoRC(22, SIDE_COL); cout << "                        ";
    gotoRC(23, SIDE_COL); cout << "                        ";
    gotoRC(24, SIDE_COL); cout << "                        ";
}

void showTurn(int player)
{
    gotoRC(22, SIDE_COL);
    if(player==1) cout << " >> PLAYER 1 ($) TURN <<";
    else          cout << " >> PLAYER 2 (&) TURN <<";
}

void showStatus(const char* msg)
{
    gotoRC(23, SIDE_COL); cout << "                        ";
    gotoRC(24, SIDE_COL); cout << "                        ";
    gotoRC(23, SIDE_COL); cout << msg;
    wait(900);
}

void updateDice(int player, int val)
{
    int row = (player==1) ? 16 : 17;
    gotoRC(row, SIDE_COL);
    if(player==1) cout << " P1 Dice:  [" << val << "]  ";
    else          cout << " P2 Dice:  [" << val << "]  ";
}

void updatePos()
{
    gotoRC(19, SIDE_COL);
    cout << " P1 pos:  ";
    if(p1==0) cout << "---   ";
    else      cout << p1 << "    ";

    gotoRC(20, SIDE_COL);
    cout << " P2 pos:  ";
    if(p2==0) cout << "---   ";
    else      cout << p2 << "    ";
}

// ============================================================
// DICE ANIMATION
// ============================================================
int rollDice(int player)
{
    int val=0;
    while(!kbhit())
    {
        val=(rand()%6)+1;
        updateDice(player,val);
        wait(80);
    }
    getch();
    val=(rand()%6)+1;
    updateDice(player,val);
    return val;
}

// ============================================================
// TURN LOGIC
// ============================================================
bool doTurn(int player)
{
    showTurn(player);
    int dice = rollDice(player);
    int &pos     = (player==1) ? p1 : p2;
    int &started = (player==1) ? time1 : time2;
    char token   = (player==1) ? '$' : '&';

    if(started==0)
    {
        if(dice==6)
        {
            started=1; pos=1;
            drawPlayer(pos,token);
            updatePos();
            showStatus(" Entered the board! ");
        }
        else showStatus(" Need 6 to start!   ");
        return false;
    }

    int newPos = pos+dice;
    if(newPos>100) { showStatus(" Too high! Stay put."); return false; }

    drawPlayer(pos,token,true);
    pos=newPos;

    int after=applySnakeLadder(pos);
    if(after!=pos)
    {
        if(after>pos) showStatus(" LADDER! Climb up!  ");
        else          showStatus(" SNAKE!  Slide down!");
        pos=after;
    }
    else showStatus("                    ");

    drawPlayer(pos,token);
    updatePos();

    if(pos==100)
    {
        gotoRC(25,SIDE_COL);
        if(player==1) cout << " *** PLAYER 1 WINS! ***";
        else          cout << " *** PLAYER 2 WINS! ***";
        return true;
    }

    if(dice==6)
    {
        showStatus(" Rolled 6! Go again!");
        return doTurn(player);
    }
    return false;
}

// ============================================================
// MAIN
// ============================================================
int main()
{
    system("mode con: cols=70 lines=32");
    system("cls");
    hideCursor();
    srand((unsigned)time(NULL));

    print_board();
    print_numbers();
    drawSidebar();
    updatePos();

    bool over=false; int turn=1;
    while(!over)
    {
        over=doTurn(turn);
        if(!over) turn=(turn==1)?2:1;
    }

    gotoRC(27,SIDE_COL); cout << " Press any key to exit";
    getch();
    return 0;
}
