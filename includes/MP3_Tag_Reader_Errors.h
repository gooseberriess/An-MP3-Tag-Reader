#ifndef MP3_TAG_READER_MP3_TAG_READER_ERRORS_H
#define MP3_TAG_READER_MP3_TAG_READER_ERRORS_H
#include <stdint.h>
typedef enum
{
    OK = (uint8_t)1,
    FILE_SYSTEM_ERR,
    UNEXPECTED_EOF,
    UNSUPPORTED_CHARACTER_ENCODING,
    NO_METADATA_FOUND,
    NO_TAG_FOUND

}ErrorType;


void show_error(const char *message, _Bool is_fatal);
void check_error(ErrorType error_type);
#endif //MP3_TAG_READER_MP3_TAG_READER_ERRORS_H
