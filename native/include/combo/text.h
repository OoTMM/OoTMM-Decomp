#ifndef COMBO_TEXT_H
#define COMBO_TEXT_H

#include <PR/ultratypes.h>

#if defined(__OOT__)
#define TEXT_STR_RED        "\x05\x41"
#define TEXT_STR_GREEN      "\x05\x42"
#define TEXT_STR_BLUE       "\x05\x43"
#define TEXT_STR_YELLOW     "\x05\x46"
#define TEXT_STR_LIGHTBLUE  "\x05\x44"
#define TEXT_STR_PINK       "\x05\x45"
#define TEXT_STR_SILVER     "\x05\x48"
#define TEXT_STR_ORANGE     "\x05\x49"
#define TEXT_STR_END        "\x02"
#define TEXT_BUFFER(play)   ((char*)((play)->msgCtx.font.msgBuf))
#endif

#if defined(__MM__)
#define TEXT_STR_RED        "\x01"
#define TEXT_STR_GREEN      "\x02"
#define TEXT_STR_BLUE       "\x03"
#define TEXT_STR_YELLOW     "\x04"
#define TEXT_STR_LIGHTBLUE  "\x05"
#define TEXT_STR_PINK       "\x06"
#define TEXT_STR_SILVER     "\x07"
#define TEXT_STR_ORANGE     "\x08"
#define TEXT_STR_END        "\xbf"
#define TEXT_BUFFER(play)   ((play)->msgCtx.font.msgBuf.schar + 11)
#endif

#define TF_NONE         0
#define TF_CAPITALIZE   (1 << 0)
#define TF_PREPOS       (1 << 1)
#define TF_PROGRESSIVE  (1 << 2)
#define TF_SIGNAL       (1 << 3)
#define TF_PLURAL       (1 << 4)
#define TF_NOCLOAK      (1 << 5)

void Text_AppendStr(char** buf, const char* str);
void Text_AppendDefaultColor(char** buf);
void Text_AppendItemName(char** buf, s16 gi, int flags);

#endif
