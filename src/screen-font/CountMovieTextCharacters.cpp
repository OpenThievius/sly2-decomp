// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmovietext.h"
extern "C" {
void RewindMovieText(CMOVIETEXT *, u8 *);
unsigned char ReadMovieTextChar(CMOVIETEXT *);

// Counts the characters of the text, its codes left out.
int CountMovieTextCharacters(CMOVIETEXT *text)
{
    int count = 0;
    RewindMovieText(text, 0);
    while (ReadMovieTextChar(text) != 0) {
        count++;
    }
    return count;
}
}
