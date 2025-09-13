#ifndef Q2TOKEN_H
#define Q2TOKEN_H

enum Q2TokenType { Q2_A, Q2_B, Q2_C, Q2_ENDFILE, Q2_UNKNOWN };

struct Q2Token {
    Q2TokenType type;
    int line;
    char ch;
    Q2Token(Q2TokenType t = Q2_UNKNOWN, int ln = 1, char c = 0) : type(t), line(ln), ch(c) {}
};

#endif // Q2TOKEN_H
