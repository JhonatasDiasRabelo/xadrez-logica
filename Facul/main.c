#include <stdio.h>
#include <stdbool.h>

#define EMPTY '.'

char board[8][8];

bool onBoard(int r, int c) {
    return r >= 0 && r < 8 && c >= 0 && c < 8;
}

bool isWhite(char p) { return (p >= 'A' && p <= 'Z'); }
bool isBlack(char p) { return (p >= 'a' && p <= 'z'); }

bool isEnemy(char p, char color) {
    if (color == 'w') return isBlack(p);
    return isWhite(p);
}

void printBoard() {
    printf("\n    0 1 2 3 4 5 6 7\n");
    printf("   -----------------\n");
    for(int i=0;i<8;i++){
        printf("%d | ", i);
        for(int j=0;j<8;j++){
            printf("%c ", board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

// ------------------ Cavalo ---------------------

bool isValidKnight(int r, int c, int nr, int nc, char color) {
    int moves[8][2] = {
        {2,1},{2,-1},{-2,1},{-2,-1},
        {1,2},{1,-2},{-1,2},{-1,-2}
    };

    for (int i = 0; i < 8; i++) {
        if (r + moves[i][0] == nr && c + moves[i][1] == nc) {
            char p = board[nr][nc];
            return (p == EMPTY || isEnemy(p, color));
        }
    }

    return false;
}

// ------------------ Peão ---------------------

bool isValidPawn(int r, int c, int nr, int nc, char color) {
    int dir = (color == 'w') ? -1 : +1;
    int startRow = (color == 'w') ? 6 : 1;

    // Mov. simples
    if (nc == c && nr == r + dir && board[nr][nc] == EMPTY)
        return true;

    // Mov. duplo
    if (r == startRow && nc == c &&
        nr == r + 2 * dir &&
        board[r + dir][c] == EMPTY &&
        board[nr][nc] == EMPTY)
        return true;

    // Capturas
    if (nr == r + dir && (nc == c-1 || nc == c+1) &&
        isEnemy(board[nr][nc], color))
        return true;

    return false;
}

// ------------------ Movimentos deslizantes ---------------------

bool slideCheck(int r, int c, int nr, int nc, char color, int dr, int dc) {
    int x = r + dr;
    int y = c + dc;

    while (onBoard(x,y)) {
        if (x == nr && y == nc) {
            return board[nr][nc] == EMPTY || isEnemy(board[nr][nc], color);
        }
        if (board[x][y] != EMPTY)
            return false;
        x += dr;
        y += dc;
    }
    return false;
}

bool isValidBishop(int r, int c, int nr, int nc, char color) {
    return slideCheck(r,c,nr,nc,color,1,1)
        || slideCheck(r,c,nr,nc,color,1,-1)
        || slideCheck(r,c,nr,nc,color,-1,1)
        || slideCheck(r,c,nr,nc,color,-1,-1);
}

bool isValidRook(int r, int c, int nr, int nc, char color) {
    return slideCheck(r,c,nr,nc,color,1,0)
        || slideCheck(r,c,nr,nc,color,-1,0)
        || slideCheck(r,c,nr,nc,color,0,1)
        || slideCheck(r,c,nr,nc,color,0,-1);
}

bool isValidQueen(int r, int c, int nr, int nc, char color) {
    return isValidBishop(r,c,nr,nc,color) || isValidRook(r,c,nr,nc,color);
}

// ------------------ Rei ---------------------

bool isValidKing(int r, int c, int nr, int nc, char color) {
    if (!onBoard(nr,nc)) return false;

    if (abs(nr-r) <= 1 && abs(nc-c) <= 1) {
        char p = board[nr][nc];
        return (p == EMPTY || isEnemy(p, color));
    }
    return false;
}

// ------------------ Identificar peça e validar movimento ---------------------

bool isValidMove(int r, int c, int nr, int nc) {
    char p = board[r][c];
    if (p == EMPTY) return false;

    char color = isWhite(p) ? 'w' : 'b';

    switch (p) {
        case 'P': case 'p': return isValidPawn(r,c,nr,nc,color);
        case 'N': case 'n': return isValidKnight(r,c,nr,nc,color);
        case 'B': case 'b': return isValidBishop(r,c,nr,nc,color);
        case 'R': case 'r': return isValidRook(r,c,nr,nc,color);
        case 'Q': case 'q': return isValidQueen(r,c,nr,nc,color);
        case 'K': case 'k': return isValidKing(r,c,nr,nc,color);
    }
    return false;
}

// ------------------ Jogo ---------------------

void initBoard() {
    char temp[8][8] = {
        {'r','n','b','q','k','b','n','r'},
        {'p','p','p','p','p','p','p','p'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'.','.','.','.','.','.','.','.'},
        {'P','P','P','P','P','P','P','P'},
        {'R','N','B','Q','K','B','N','R'}
    };

    for(int i=0;i<8;i++)
        for(int j=0;j<8;j++)
            board[i][j] = temp[i][j];
}

int main() {
    initBoard();

    char turn = 'w'; // brancas começam

    while (1) {
        printBoard();

        printf("Vez das %s.\n", (turn=='w') ? "BRANCAS" : "PRETAS");

        int r, c, nr, nc;

        printf("Selecione a peça (linha coluna): ");
        scanf("%d %d", &r, &c);

        if (!onBoard(r,c) ||
            board[r][c] == EMPTY ||
            (turn=='w' && isBlack(board[r][c])) ||
            (turn=='b' && isWhite(board[r][c]))) {
            printf("Peça inválida! Tente novamente.\n");
            continue;
        }

        printf("Mover para (linha coluna): ");
        scanf("%d %d", &nr, &nc);

        if (isValidMove(r,c,nr,nc)) {
            board[nr][nc] = board[r][c];
            board[r][c] = EMPTY;

            // troca turno
            turn = (turn=='w') ? 'b' : 'w';
        } else {
            printf("Movimento inválido!\n");
        }
    }

    return 0;
}
