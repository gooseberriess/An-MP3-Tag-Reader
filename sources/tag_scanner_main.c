#include<stdio.h>

#include "MP3_Tag_Scanner.h"
#include "app_strings.h"


ErrorType mp3_tag_scanner(const char *filename)
{
    FILE *file = fopen(filename, "rb");
    if (file == nullptr)
    {
        return FILE_SYSTEM_ERR;
    }

    TagType tag_type = NO_TAG;

    /*
     * CHECK IF ID3v2.
     */

    // Check if the tag is ID3v2.
    tag_type = determine_if_id3v2(file); // Determine if the tag is an ID3v2 tag.

    // If the tag_type is not NOT_ID3v2, then it must be ID3v2, so run the following block:
    if (tag_type != NOT_ID3v2)
    {
        ErrorType return_val = display_attributes_id3v2(file, filename,tag_type);
        fclose(file);
        return return_val;
    }

    /*
     * CHECK IF ID3v1.
     */

    // Check if the tag is ID3v1.
    tag_type = determine_if_id3v1(file); // Determine if the tag is an ID3v1 tag.

    // If the tag_type is not NOT_ID3v1, then it must be ID3v1, so run the following block.
    if (tag_type != NOT_ID3v1)
    {
        ErrorType return_val = display_attributes_id3v1(file,filename,tag_type);
        fclose(file);
        return return_val;
    }

    // No readable tag found.
    fclose(file);
    return NO_TAG_FOUND;
}
