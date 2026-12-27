// SPDX-License-Identifier: GPL-3.0-or-later
#include "cmovietext.h"
#include "cmovietext_api.h"
extern "C" {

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
