#include<iostream>
#include<windows.h>
#include<conio.h>
using namespace std;

// ============================================================
// LAYOUT — small cells so everything fits in 80x40 console
// Cell: 4 wide, 3 tall => Board: 32 cols wide, 24 rows tall
// Sidebar starts at col 35
// ============================================================
#define CW 4   // cell width
#define CH 3   // cell height
#define SC 35  // sidebar column

int boardOffsetRow = 1; // board starts 1 row down (space for top label)

void gotoRC(int r, int c)
{
    COORD p; p.X=c; p.Y=r;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),p);
}
void hideCursor()
{
    CONSOLE_CURSOR_INFO ci; ci.dwSize=1; ci.bVisible=FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&ci);
}

// ============================================================
// DRAW ONE CELL
// ============================================================
void drawCell(int bRow, int bCol, char piece, bool selected=false)
{
    bool dark = (bRow+bCol)%2==1;
    char fill  = dark ? (char)176 : ' ';
    if(selected) fill = '-';

    int r = boardOffsetRow + bRow*CH;
    int c = bCol*CW;

    // Top row
    gotoRC(r, c);
    for(int i=0;i<CW;i++) cout<<(char)196;

    // Middle row: border + fill + piece + fill + border
    gotoRC(r+1, c);   cout<<(char)179;
    gotoRC(r+1, c+1); cout<<fill;
    gotoRC(r+1, c+2); cout<<(piece==' '?fill:piece);
    gotoRC(r+1, c+3); cout<<(char)179;

    // Bottom row
    gotoRC(r+2, c);
    for(int i=0;i<CW;i++) cout<<(char)196;
}

// ============================================================
// DRAW FULL BOARD + labels
// ============================================================
void drawBoard(char board[8][8], int selR=-1, int selC=-1)
{
    // Column labels (a-h) at top
    for(int c=0;c<8;c++)
    {
        gotoRC(0, c*CW+2);
        cout<<(char)('a'+c);
    }

    for(int r=0;r<8;r++)
    {
        // Row label
        gotoRC(boardOffsetRow+r*CH+1, 8*CW+1);
        cout<<(8-r);

        for(int c=0;c<8;c++)
        {
            bool sel=(r==selR&&c==selC);
            drawCell(r,c,board[r][c],sel);
        }
    }
}

// ============================================================
// PIECE / PLAYER HELPERS
// ============================================================
bool isWhite(char p){ return p>='A'&&p<='Z'; }
bool isBlack(char p){ return p>='a'&&p<='z'; }
bool isEmpty(char p){ return p==' '; }
bool inBounds(int r,int c){ return r>=0&&r<8&&c>=0&&c<8; }

bool isOwn(char board[8][8],int r,int c,char pl)
{
    char p=board[r][c];
    if(isEmpty(p)) return false;
    return (pl=='w')?isWhite(p):isBlack(p);
}
bool isEnemy(char board[8][8],int r,int c,char pl)
{
    char p=board[r][c];
    if(isEmpty(p)) return false;
    return (pl=='w')?isBlack(p):isWhite(p);
}

bool pathClear(char board[8][8],int sr,int sc,int dr,int dc)
{
    int rS=(dr>sr)?1:(dr<sr)?-1:0;
    int cS=(dc>sc)?1:(dc<sc)?-1:0;
    int r=sr+rS, c=sc+cS;
    while(r!=dr||c!=dc){ if(!isEmpty(board[r][c]))return false; r+=rS; c+=cS; }
    return true;
}

// ============================================================
// MOVE VALIDATORS
// ============================================================
bool movePawn(char board[8][8],int sr,int sc,int dr,int dc,char pl)
{
    int dir=(pl=='w')?-1:1;
    int startR=(pl=='w')?6:1;
    if(sc==dc&&dr==sr+dir&&isEmpty(board[dr][dc])) return true;
    if(sc==dc&&sr==startR&&dr==sr+2*dir&&isEmpty(board[sr+dir][sc])&&isEmpty(board[dr][dc])) return true;
    if(abs(dc-sc)==1&&dr==sr+dir&&isEnemy(board,dr,dc,pl)) return true;
    return false;
}
bool moveKnight(int sr,int sc,int dr,int dc)
{ int rd=abs(dr-sr),cd=abs(dc-sc); return(rd==2&&cd==1)||(rd==1&&cd==2); }
bool moveRook(char board[8][8],int sr,int sc,int dr,int dc)
{ return (sr==dr||sc==dc)&&pathClear(board,sr,sc,dr,dc); }
bool moveBishop(char board[8][8],int sr,int sc,int dr,int dc)
{ return abs(dr-sr)==abs(dc-sc)&&pathClear(board,sr,sc,dr,dc); }
bool moveQueen(char board[8][8],int sr,int sc,int dr,int dc)
{ return moveRook(board,sr,sc,dr,dc)||moveBishop(board,sr,sc,dr,dc); }
bool moveKing(int sr,int sc,int dr,int dc)
{ return abs(dr-sr)<=1&&abs(dc-sc)<=1&&(dr!=sr||dc!=sc); }

bool isValidMove(char board[8][8],int sr,int sc,int dr,int dc,char pl)
{
    if(!inBounds(sr,sc)||!inBounds(dr,dc)) return false;
    if(isOwn(board,dr,dc,pl)) return false;
    char p=toupper(board[sr][sc]);
    switch(p){
        case 'P': return movePawn  (board,sr,sc,dr,dc,pl);
        case 'N': return moveKnight(sr,sc,dr,dc);
        case 'R': return moveRook  (board,sr,sc,dr,dc);
        case 'B': return moveBishop(board,sr,sc,dr,dc);
        case 'Q': return moveQueen (board,sr,sc,dr,dc);
        case 'K': return moveKing  (sr,sc,dr,dc);
    }
    return false;
}

// ============================================================
// SIDEBAR HELPERS
// ============================================================
void sidebarLine(int row, const char* txt)
{
    gotoRC(row, SC);
    // Clear line first
    cout<<"                        ";
    gotoRC(row, SC);
    cout<<txt;
}

void showMsg(const char* line1, const char* line2="")
{
    sidebarLine(16, line1);
    sidebarLine(17, line2);
}

void drawSidebar(char player)
{
    sidebarLine(0,  "==== CHESS ====");
    sidebarLine(1,  "Uppercase = White");
    sidebarLine(2,  "Lowercase = Black");
    sidebarLine(3,  "---------------");
    sidebarLine(4,  "R/r = Rook");
    sidebarLine(5,  "N/n = Knight");
    sidebarLine(6,  "B/b = Bishop");
    sidebarLine(7,  "Q/q = Queen");
    sidebarLine(8,  "K/k = King");
    sidebarLine(9,  "P/p = Pawn");
    sidebarLine(10, "---------------");
    sidebarLine(11, "Input format:");
    sidebarLine(12, "  row col");
    sidebarLine(13, "  e.g: 6 4");
    sidebarLine(14, "---------------");
    if(player=='w')
        sidebarLine(15, ">> WHITE'S TURN");
    else
        sidebarLine(15, ">> BLACK'S TURN");
}

// ============================================================
// INPUT AREA (below board)
// ============================================================
#define INPUT_ROW 26  // below 8*CH+1 = 25

void clearInputArea()
{
    for(int i=0;i<3;i++){
        gotoRC(INPUT_ROW+i,0);
        cout<<"                                ";
    }
}

// ============================================================
// PAWN PROMOTION
// ============================================================
void promote(char board[8][8],int r,int c,char pl)
{
    clearInputArea();
    gotoRC(INPUT_ROW,0);
    cout<<"Promote! Q R B N: ";
    char ch; cin>>ch; ch=toupper(ch);
    if(ch!='Q'&&ch!='R'&&ch!='B'&&ch!='N') ch='Q';
    board[r][c]=(pl=='w')?ch:(char)tolower(ch);
}

// ============================================================
// MAIN
// ============================================================
int main()
{
    system("mode con: cols=62 lines=30");
    system("cls");
    hideCursor();
    srand(0);

    char board[8][8]={
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {' ',' ',' ',' ',' ',' ',' ',' '},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };

    char player='w';
    drawBoard(board);
    drawSidebar(player);

    while(true)
    {
        int sr,sc,dr,dc;

        // --- GET FROM ---
        clearInputArea();
        gotoRC(INPUT_ROW,0); cout<<"From (row col): ";
        // show cursor for input
        CONSOLE_CURSOR_INFO ci; ci.dwSize=10; ci.bVisible=TRUE;
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&ci);
        cin>>sr>>sc;
        ci.bVisible=FALSE; SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&ci);

        if(!inBounds(sr,sc)||!isOwn(board,sr,sc,player))
        {
            showMsg("! Pick your own piece","");
            continue;
        }

        // Highlight selected
        drawBoard(board,sr,sc);

        // --- GET TO ---
        clearInputArea();
        gotoRC(INPUT_ROW,0); cout<<"To   (row col): ";
        ci.bVisible=TRUE; SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&ci);
        cin>>dr>>dc;
        ci.bVisible=FALSE; SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&ci);

        if(!inBounds(dr,dc))
        { showMsg("! Out of bounds",""); drawBoard(board); continue; }

        if(isValidMove(board,sr,sc,dr,dc,player))
        {
            bool kingCap=(toupper(board[dr][dc])=='K');
            board[dr][dc]=board[sr][sc];
            board[sr][sc]=' ';

            if(toupper(board[dr][dc])=='P'&&(dr==0||dr==7))
                promote(board,dr,dc,player);

            drawBoard(board);
            showMsg("Move OK!","");

            if(kingCap)
            {
                if(player=='w') sidebarLine(19,"*** WHITE WINS! ***");
                else            sidebarLine(19,"*** BLACK WINS! ***");
                clearInputArea();
                gotoRC(INPUT_ROW,0); cout<<"Press any key...";
                ci.bVisible=TRUE; SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE),&ci);
                getch(); break;
            }

            player=(player=='w')?'b':'w';
            drawSidebar(player);
        }
        else
        {
            drawBoard(board);
            showMsg("! Invalid move","Try again.");
        }
    }
    return 0;
}
