// SPDX-License-Identifier: GPL-3.0-or-later
struct CMOVIETEXT {
    char unknown_0x0[4];
    char *cursor;
};
extern "C" {
int CMovieText_ChNext(CMOVIETEXT *);
void CMovieText_Reset(CMOVIETEXT *, int);

// Ends the text after its first characterCount characters and the one that follows them.
void CMovieText_Trim(CMOVIETEXT *text, int characterCount) {
    CMovieText_Reset(text, 0);
    while (CMovieText_ChNext(text) != 0) {
        if (characterCount == 0) {
            break;
        }
        characterCount -= 1;
    }
    *text->cursor = 0;
}
}
