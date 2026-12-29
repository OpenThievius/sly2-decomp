// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .data 0X2C830C-0X2C8358 (piece data/sdk_2c49d4), one global per Splat label: written by scripts/build/make_data_files.py,
// listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

#include "padstrings.h"

extern const PADSTRINGS D_002AB720;

// data-ok: typed from scePadInit (the debug flag) and the pad state names, retail's bytes at 0X2C830C
PADDATA g_paddata = {1,
                      {D_002AB720.chzDisconnect, D_002AB720.chzEmpty, D_002AB720.chzFindCtp1, D_002AB720.chzEmpty,
                       D_002AB720.chzEmpty, D_002AB720.chzExecCmd, D_002AB720.chzStable, D_002AB720.chzError,
                       D_002AB720.chzComplete, D_002AB720.chzFailed, D_002AB720.chzBusy},
                      0,
                      {'P', 's', 'I', 'I', 'l', 'i', 'b', 'm', 'c', ' ', ' ', ' ', '3', '0', '0', '0'}};

// data-ok: retail's bytes at 0X2C8350
unsigned int g_mcFunctionCurrent = 0;

// data-ok: retail's bytes at 0X2C8354
unsigned int g_idSemaMc = 0xffffffff;
