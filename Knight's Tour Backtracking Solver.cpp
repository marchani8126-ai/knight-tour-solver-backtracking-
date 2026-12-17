#include <iostream>
using namespace std;

#ifdef _WIN32
#include <windows.h>
#define CLEAR_SCREEN() system("cls")
#define DELAY_MS(ms) Sleep(ms)
#else
#include <unistd.h>
#include <cstdlib>
#define CLEAR_SCREEN() system("clear")
#define DELAY_MS(ms) usleep((ms) * 1000)
#endif

class CNode {
public:
    char** info;
    CNode* pnxt;
    int kr;
    int kc;
    int** path;
    int steps;
};

class CStack {
public:
    CNode* pHead = NULL;
    void push(CNode* p) {
        p->pnxt = pHead;
        pHead = p;
    }
    CNode* pop() {
        CNode* p = pHead;
        pHead = pHead->pnxt;
        p->pnxt = NULL;
        return p;
    }
};

CNode* CreatInit(int R, int C) {
    CNode* pnn = new CNode();
    pnn->info = new char* [R];
    for (int r = 0; r < R; r++) {
        pnn->info[r] = new char[C];
        for (int c = 0; c < C; c++) {
            pnn->info[r][c] = ' ';
        }
    }
    pnn->path = new int* [R * C];
    for (int i = 0; i < R * C; i++) {
        pnn->path[i] = new int[2];
        pnn->path[i][0] = -1;
        pnn->path[i][1] = -1;
    }
    pnn->path[0][0] = 0;
    pnn->path[0][1] = 0;
    pnn->steps = 1;
    pnn->kc = 0;
    pnn->kr = 0;
    pnn->pnxt = NULL;
    return pnn;
}

void DeleteNode(CNode* p, int R, int C) {
    for (int r = 0; r < R; r++) {
        delete[] p->info[r];
    }
    delete[] p->info;
    for (int i = 0; i < R * C; i++) {
        delete[] p->path[i];
    }
    delete[] p->path;
    delete p;
}

int GoodChild(CNode* p, int ch, int C, int R) {

    if (ch == 1 && p->kr - 2 >= 0 && p->kc + 1 < C && p->info[p->kr - 2][p->kc + 1] == ' ') {
        p->info[p->kr - 2][p->kc + 1] = 'x';
        p->kc++;
        p->kr -= 2;
        return 1;
    }
    else if (ch == 2 && p->kr - 2 >= 0 && p->kc - 1 >= 0 && p->info[p->kr - 2][p->kc - 1] == ' ') {
        p->info[p->kr - 2][p->kc - 1] = 'x';
        p->kc--;
        p->kr -= 2;
        return 1;
    }
    else if (ch == 3 && p->kr - 1 >= 0 && p->kc + 2 < C && p->info[p->kr - 1][p->kc + 2] == ' ') {
        p->info[p->kr - 1][p->kc + 2] = 'x';
        p->kc += 2;
        p->kr--;
        return 1;
    }
    else if (ch == 4 && p->kr - 1 >= 0 && p->kc - 2 >= 0 && p->info[p->kr - 1][p->kc - 2] == ' ') {
        p->info[p->kr - 1][p->kc - 2] = 'x';
        p->kc -= 2;
        p->kr--;
        return 1;
    }
    else if (ch == 5 && p->kr + 1 < R && p->kc + 2 < C && p->info[p->kr + 1][p->kc + 2] == ' ') {
        p->info[p->kr + 1][p->kc + 2] = 'x';
        p->kc += 2;
        p->kr++;
        return 1;
    }
    else if (ch == 6 && p->kr + 1 < R && p->kc - 2 >= 0 && p->info[p->kr + 1][p->kc - 2] == ' ') {
        p->info[p->kr + 1][p->kc - 2] = 'x';
        p->kc -= 2;
        p->kr++;
        return 1;
    }
    else if (ch == 7 && p->kr + 2 < R && p->kc + 1 < C && p->info[p->kr + 2][p->kc + 1] == ' ') {
        p->info[p->kr + 2][p->kc + 1] = 'x';
        p->kc++;
        p->kr += 2;
        return 1;
    }
    else if (ch == 8 && p->kr + 2 < R && p->kc - 1 >= 0 && p->info[p->kr + 2][p->kc - 1] == ' ') {
        p->info[p->kr + 2][p->kc - 1] = 'x';
        p->kc--;
        p->kr += 2;
        return 1;
    }
    else {
        return 0;
    }
}

void PrintBoard(CNode* p, int n) {
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            cout << p->info[r][c] << '|';
        }
        cout << endl;
    }
    cout << endl;
}

void ShowTour(int** last, int R, int C) {
    for (int step = 0; step < R * C; step++) {
        CLEAR_SCREEN();
        cout << "last tour - move " << step + 1 << " of " << R * C << endl << endl;
        for (int r = 0; r < R; r++) {
            for (int c = 0; c < C; c++) {
                char ch = ' ';
                for (int i = 0; i < step; i++) {
                    if (last[i][0] == r && last[i][1] == c) {
                        ch = 'x';
                    }
                }
                if (last[step][0] == r && last[step][1] == c) {
                    ch = '7';
                }
                cout << ch << '|';
            }
            cout << endl;
        }
        cout << flush;
        DELAY_MS(500);
    }
    cout << endl;
}

int good_sol(CNode* p, int R, int C) {
    int ctbad = 0;
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            if (p->info[i][j] != 'x') {
                return 0;
            }
        }
    }
    return 1;
}

void HappyFamily(CNode* pFthr, CStack& S, int& sol, int R, int C, int** last) {
    int good = 1;
    for (int ch = 1; ch <= 8; ch++) {
        CNode* pnn = new CNode();
        pnn->info = new char* [R];
        for (int r = 0; r < R; r++) {
            pnn->info[r] = new char[C];
            for (int c = 0; c < C; c++) {
                pnn->info[r][c] = pFthr->info[r][c];
            }
        }
        pnn->kc = pFthr->kc;
        pnn->kr = pFthr->kr;
        pnn->pnxt = NULL;
        pnn->path = new int* [R * C];
        for (int i = 0; i < R * C; i++) {
            pnn->path[i] = new int[2];
            pnn->path[i][0] = pFthr->path[i][0];
            pnn->path[i][1] = pFthr->path[i][1];
        }
        pnn->steps = pFthr->steps;

        if (GoodChild(pnn, ch, C, R) == 1) {
            pnn->path[pnn->steps][0] = pnn->kr;
            pnn->path[pnn->steps][1] = pnn->kc;
            pnn->steps++;
            if (good_sol(pnn, R, C) == 1) {
                sol++;
                for (int i = 0; i < R * C; i++) {
                    last[i][0] = pnn->path[i][0];
                    last[i][1] = pnn->path[i][1];
                }
                DeleteNode(pnn, R, C);
                break;
            }
            else {
                S.push(pnn);
            }
        }
        else {
            DeleteNode(pnn, R, C);
        }
    }
    DeleteNode(pFthr, R, C);
}

void BK(int& sol, int r, int c) {
    CStack S;
    CNode* pnn;
    CNode* pFthr;

    int** last = new int* [r * c];
    for (int i = 0; i < r * c; i++) {
        last[i] = new int[2];
    }

    pnn = CreatInit(r, c);
    pnn->info[0][0] = 'x';
    S.push(pnn);
    while (S.pHead != NULL) {
        pFthr = S.pop();
        HappyFamily(pFthr, S, sol, r, c, last);
    }

    if (sol > 0) {
        ShowTour(last, r, c);
    }
    for (int i = 0; i < r * c; i++) {
        delete[] last[i];
    }
    delete[] last;
}

int main() {
    int sol = 0, r = 0, c = 0;
    cin >> r >> c;

    BK(sol, r, c);
    cout << endl << "there is " << sol << " solutions";
}