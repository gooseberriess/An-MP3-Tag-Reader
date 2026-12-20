#ifndef MP3_TAG_READER_MP3_TAG_READER_H
#define MP3_TAG_READER_MP3_TAG_READER_H

#define TAG_DATA_SIZE 1024
#define SOFTWARE_VERSION "1.0.0"
#define show_version() { \
    printf("MP3 Tag Reader version : %s",SOFTWARE_VERSION); \
}


#include <stdint.h>
#include <stdio.h>

typedef enum
{
    SCANNER=(uint8_t)1,
    MODIFIER,
    ERROR,
    HELP,
    VERSION
}Action;

typedef enum
{
    TITLE=(uint8_t)1,
    TRACK,
    ARTIST,
    ALBUM,
    YEAR,
    COMMENT,
    GENRE,
    NONE
}Tag;

typedef struct
{
    char filename[FILENAME_MAX];
    Tag tag_field;
    char tag_data[TAG_DATA_SIZE];
    Action action;
}DecisionInfo;

void mp3_tag_modifier(const char *filename, Tag tag_field, const char *tag_data);
void show_help();


DecisionInfo examine_parameters(int argc, char *argv[]);

#endif //MP3_TAG_READER_MP3_TAG_READER_H
