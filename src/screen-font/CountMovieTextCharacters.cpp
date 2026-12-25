// SPDX-License-Identifier: GPL-3.0-or-later
struct CMOVIETEXT;
extern "C" {
void RewindMovieText(CMOVIETEXT *, int);
int ReadMovieTextChar(CMOVIETEXT *);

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
