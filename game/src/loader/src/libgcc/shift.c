/*
 * 64-bit shift helpers that GCC emits calls to on 32-bit MIPS.
 * They live in the loader so both games share them (via --just-symbols).
 *
 * Only 32-bit operations are used here, so the compiler cannot turn these
 * back into calls to themselves.
 */

typedef unsigned int u32;
typedef int s32;

/* Big-endian: the high word comes first */
typedef union
{
    long long ll;
    struct
    {
        s32 high;
        u32 low;
    } s;
}
DWunion;

long long __ashldi3(long long u, int b)
{
    DWunion uu;
    DWunion w;
    int bm;

    if (b == 0)
        return u;

    uu.ll = u;
    bm = 32 - b;
    if (bm <= 0)
    {
        w.s.low = 0;
        w.s.high = (s32)(uu.s.low << -bm);
    }
    else
    {
        w.s.low = uu.s.low << b;
        w.s.high = (s32)(((u32)uu.s.high << b) | (uu.s.low >> bm));
    }
    return w.ll;
}

long long __ashrdi3(long long u, int b)
{
    DWunion uu;
    DWunion w;
    int bm;

    if (b == 0)
        return u;

    uu.ll = u;
    bm = 32 - b;
    if (bm <= 0)
    {
        /* Sign extension */
        w.s.high = uu.s.high >> 31;
        w.s.low = (u32)(uu.s.high >> -bm);
    }
    else
    {
        w.s.high = uu.s.high >> b;
        w.s.low = ((u32)uu.s.high << bm) | (uu.s.low >> b);
    }
    return w.ll;
}

long long __lshrdi3(long long u, int b)
{
    DWunion uu;
    DWunion w;
    int bm;

    if (b == 0)
        return u;

    uu.ll = u;
    bm = 32 - b;
    if (bm <= 0)
    {
        w.s.high = 0;
        w.s.low = (u32)uu.s.high >> -bm;
    }
    else
    {
        w.s.high = (s32)((u32)uu.s.high >> b);
        w.s.low = ((u32)uu.s.high << bm) | (uu.s.low >> b);
    }
    return w.ll;
}
