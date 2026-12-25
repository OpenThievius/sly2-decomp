// SPDX-License-Identifier: GPL-3.0-or-later
struct CMOVIETEXT;
extern "C" {
void CMovieText_Reset(CMOVIETEXT *, int);
int CMovieText_ChNext(CMOVIETEXT *);

// Counts the characters of the text, its codes left out.
int CMovieText_Cch(CMOVIETEXT *text)
{
    int count = 0;
    CMovieText_Reset(text, 0);
    while (CMovieText_ChNext(text) != 0) {
        count++;
    }
    return count;
}
}
