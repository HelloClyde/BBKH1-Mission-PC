#undef NDEBUG
#include "platform/text_encoding.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

/** Exercise Chinese names and invalid user input without relying on platform iconv. */
int main(void)
{
    char *text = mission_gbk_to_utf8("A\xb9\xe2\xc3\xf7\xb3\xc7");
    assert(text && !strcmp(text, "A\xe5\x85\x89\xe6\x98\x8e\xe5\x9f\x8e"));
    char *roundtrip = mission_utf8_to_gbk(text);
    assert(roundtrip && !strcmp(roundtrip, "A\xb9\xe2\xc3\xf7\xb3\xc7"));
    free(text); free(roundtrip);
    text = mission_utf8_to_gbk("\xf0\x9f\x90\xb8\xe4\xbd\xa0\xe5\xa5\xbd");
    assert(text && !strcmp(text, "?\xc4\xe3\xba\xc3")); free(text);
    text = mission_utf8_to_gbk("\xe4\xbd");
    assert(text && !strcmp(text, "??")); free(text);
    text = mission_utf8_to_gbk("\xed\xa0\x80");
    assert(text && !strcmp(text, "?")); free(text);
    text = mission_gbk_to_utf8("x\x81");
    assert(text && !strcmp(text, "x?")); free(text);
    return 0;
}
