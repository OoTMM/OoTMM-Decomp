#include <combo/text.h>
#include <combo/item.h>

extern const char* kGetItemNames[];

void Text_AppendStr(char** buf, const char* str)
{
    char* dst;
    int i;
    char c;

    dst = *buf;
    i = 0;
    for (;;)
    {
        c = str[i];
        if (!c)
            break;
        dst[i] = c;
        i++;
    }
    *buf = dst + i;
}

void Text_AppendDefaultColor(char** buf)
{
#if defined(__OOT__)
    Text_AppendStr(buf, "\x05\x40");
#endif

#if defined(__MM__)
    char* str = *buf;
    str[0] = 0;
    *buf = str + 1;
#endif
}

void Text_AppendItemName(char** buf, s16 gi, int flags)
{
    if (gi == GI_NONE)
        return;

    Text_AppendStr(buf, kGetItemNames[gi - 1]);
    Text_AppendDefaultColor(buf);
}
