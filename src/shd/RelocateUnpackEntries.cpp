struct Entry_3DA798 { int field_0x0, field_0x4; unsigned int address; int field_0xC, field_0x10; };
extern Entry_3DA798 B_003DA798[];
/* moves the addresses that the entries ientryFirst..ientryMax hold in the cb bytes at `from` over to `to` */
extern "C" void RelocateUnpackEntries(int ientryFirst, int ientryMax, unsigned int cb, unsigned int from, unsigned int to)
{
    unsigned int end = from + cb;
    for (int ientry = ientryFirst; ientry < ientryMax; ientry++) {
        Entry_3DA798 *pentry = &B_003DA798[ientry];
        if (pentry->address >= from && pentry->address < end)
            pentry->address = to + (pentry->address - from);
    }
}
