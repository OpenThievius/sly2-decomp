// SPDX-License-Identifier: GPL-3.0-or-later
struct CMOVIETEXT {
    char unknown_0x0[4];
    char *cursor;
};
extern "C" {
int ReadMovieTextChar(CMOVIETEXT *);
void RewindMovieText(CMOVIETEXT *, int);

// Ends the text after its first characterCount characters and the one that follows them.
void TruncateMovieText(CMOVIETEXT *text, int characterCount) {
    RewindMovieText(text, 0);
    while (ReadMovieTextChar(text) != 0) {
        if (characterCount == 0) {
            break;
        }
        characterCount -= 1;
    }
    *text->cursor = 0;
}
}
