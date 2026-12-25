extern "C" void AddDmaRefs__4DMASiP2QW(void *, int, void *);

// Adds the microprogram from start to end to the VIF stream, by reference.
extern "C" void EnsureVu1Code__FP4VIFSPvT1(void *vifs, char *start, char *end)
{
    AddDmaRefs__4DMASiP2QW(vifs, (unsigned)(end - start + 15) >> 4, start);
}
