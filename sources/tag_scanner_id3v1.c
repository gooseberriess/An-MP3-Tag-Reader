#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#include "MP3_Tag_Scanner.h"
#include "app_strings.h"

#define ifseek(__stream, __off, __whence, return_value_on_error)  if(fseek(__stream,__off,__whence)!=0) { return return_value_on_error;}
#define ifread(__ptr,  __size, __n, __stream, return_value_on_error) if(fread(__ptr,1,__size,__stream)<__size){return return_value_on_error;}


TagType determine_if_id3v1(FILE *file)
{
    if (file == nullptr)
        return INVALID;

    // The last 128 byte block is where ID3v1 tag is stored. So, from the end of the file, move 128 bytes back.
    if(fseek(file, -128,SEEK_END)!=0)
    {
        return NOT_ID3v1;
    }

    // Read the first three bytes from that 128 byte block, if those bytes cannot be read, then consider the ID3v1 tag as not found.
    char id3v1[3];
    if (fread(id3v1, 1, 3, file) < 3)
    {
        return NOT_ID3v1;
    }

    // Of the first three bytes read from the 128 byte block, check if those three bytes have 'T','A','G' respectively. If so, run the following:
    if (id3v1[0] == 'T' && id3v1[1] == 'A' && id3v1[2] == 'G')
    {
        // If the 125th and 126th bytes are respectively 0x00 and not 0x00, the the tag is an ID3v1.1 tag, otherwise, it is a ID3v1.0 tag.
        uint8_t the_125th_and_126th_bytes[2]; // A variable to store the 125th and 126th bytes.
        fseek(file, -3,SEEK_END); // Move back three bytes back.
        fread(the_125th_and_126th_bytes, 1, 2, file); // Extract the 125th and 126th bytes.

        // If the 125th and 126th bytes be 0x00 and not 0x00 respectively, then conclude it as ID3v1.1.
        if (the_125th_and_126th_bytes[0] == 0x00 && the_125th_and_126th_bytes[1] != 0x00)
        {
            return ID3v1_1;
        }

        // Otherwise ID3v1.0
        return ID3v1_0;
    }

    return NOT_ID3v1;
}

ErrorType display_attributes_id3v1(FILE *file, const char *filename, TagType tag_type)
{
    if (file == nullptr)
        show_error(ERR_INTERNAL "File pointer is NULL.",true);

    // Display the filename.
    printf("Filename: %s\n",filename);

    // Display the tag type:
    switch (tag_type)
    {
        case ID3v1_0:
            printf("Tag Type: ID3 v1.0\n");
            break;
        case ID3v1_1:
            printf("Tag Type: ID3 v1.1\n");
            break;
        default:
            show_error(ERR_INTERNAL " Unknown tag type passed to display_attributes_id3v1()",true);
    }

    // Read the 128 byte block into the buffer 'the_128_byte_block[128]'.
    uint8_t the_128_byte_block[128]; // The variable to store the 128 byte block of information.

    // Move back 128 bytes from the end of the file.
    if (fseek(file,-128,SEEK_END)!=0)
    {
        return UNEXPECTED_EOF;
    }

    // Read the 128 byte block.
    if (fread(the_128_byte_block, 1, 128, file) < 128)
    {
        return UNEXPECTED_EOF;
    }

    char tag[4] = {0};
    memcpy(tag,&the_128_byte_block[0],3);
    printf("Tag Type: %s\n",tag);

    // Extract the title:
    char title[31] = {0};
    memcpy(title,&the_128_byte_block[3],30);
    printf("Title: %s\n",title);

    //Extract the artist:
    char artist[31]={0};
    memcpy(artist,&the_128_byte_block[33],30);
    printf("Artist: %s\n",artist);

    // Extract the Album:
    char album[31]={0};
    memcpy(album,&the_128_byte_block[63],30);
    printf("Album: %s\n",album);

    // Extract the Year:
    char year[5] = {0};
    memcpy(year,&the_128_byte_block[93],4);
    printf("Year: %s\n",year);

    // Extract the Comment and Track Number in the case ID3v1.1:
    if (tag_type == ID3v1_1)
    {
        char comment[31] = {0};
        uint8_t track_number = 0;
        memcpy(comment,&the_128_byte_block[97],28);
        track_number = the_128_byte_block[126];

        printf("Track Number: %d\n",track_number);
        printf("Comment: %s\n",comment);
    }

    // Extract the comment in the case ID3v1.0:
    if (tag_type == ID3v1_0)
    {
        char comment[31] = {0};
        memcpy(comment,&the_128_byte_block[97],30);
        printf("Comment: %s\n",comment);
    }

    // Extract the genre id:
    uint8_t genre_id = the_128_byte_block[127];
    printf("Genre ID: %d\n",genre_id);

    return OK;

}