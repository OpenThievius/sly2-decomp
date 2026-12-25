// SPDX-License-Identifier: GPL-3.0-or-later
// Typed by hand (make_data_files.py keeps this file)
// Retail .rodata 0X2AAD28-0X2AAD98, listed in config/us/data_files.tsv (link_image.py links it at its address and checks the bytes).

// data-ok: a message no code reads, retail's bytes at 0X2AAD28
extern const char D_002AAD28[] = "TTY: packet size larger than expect\n";

// data-ok: a message no code reads, retail's bytes at 0X2AAD50
extern const char D_002AAD50[] = "TTY: receive error";

// data-ok: a message no code reads, retail's bytes at 0X2AAD68
extern const char D_002AAD68[] = "TTY: send err %d\n";

// data-ok: a message no code reads, retail's bytes at 0X2AAD80
extern const char D_002AAD80[] = "TTY: err ti->wlen=%08x\n";
