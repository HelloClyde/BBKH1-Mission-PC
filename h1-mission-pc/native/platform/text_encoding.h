#ifndef MISSION_TEXT_ENCODING_H
#define MISSION_TEXT_ENCODING_H
/** Convert with the packaged GBK map, including on Android without system GBK iconv. */
char *mission_gbk_to_utf8(const char *text);
/** Convert UTF-8 names to the game's GBK encoding; replace unsupported characters with ?. */
char *mission_utf8_to_gbk(const char *text);
#endif
