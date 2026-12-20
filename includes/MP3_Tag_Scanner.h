#ifndef MP3_TAG_READER_MP3_TAG_SCANNER_H
#define MP3_TAG_READER_MP3_TAG_SCANNER_H
#include "MP3_Tag_Reader_Errors.h"

typedef enum
{
    NOT_ID3v2 = (uint8_t) 1,
    ID3v2_2,
    ID3v2_3,
    ID3v2_4,
    NOT_ID3v1,
    ID3v1_1,
    ID3v1_0,
    INVALID,
    NO_TAG
} TagType;

// Primary Functions
ErrorType mp3_tag_scanner(const char *filename);

// Helpers for ID3v2
TagType determine_if_id3v2(FILE *file);
ErrorType display_attributes_id3v2(FILE *file, const char *filename, TagType tag_type);
// void determine_id3v2_display_label(TagType tag_type, char *frame_id, char *display_label);
// uint32_t calculate_id3v2_tag_size(FILE *file);

// Helpers for ID3v1
TagType determine_if_id3v1(FILE *file);
ErrorType display_attributes_id3v1(FILE *file, const char *filename, TagType tag_type);

// Common


#endif //MP3_TAG_READER_MP3_TAG_SCANNER_H
