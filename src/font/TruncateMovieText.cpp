// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmovietext.h"
extern "C" {
unsigned char ReadMovieTextChar(CMOVIETEXT *text);
void RewindMovieText(CMOVIETEXT *text, u8 *newText);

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
