#include<stdio.h>
#include<string.h>

#include "MP3_Tag_Scanner.h"
#include "app_strings.h"

/*
 * Variable Convention:
 *
 * S_variable_name : When a variable name starts with S_, it means that value was acquired from the file.
 * C_variable_name : When a variable name starts with C_, it means that value was calculated / built using information from the file.
 *
 **/

// Determine the label to display for ID3v2 tag.
static void determine_id3v2_display_label(TagType tag_type, char *frame_id, char *display_label)
{
#define TOTAL_MAPPINGS_ID3v2__3_4 7
#define TOTAL_MAPPINGS_ID3v2__2 7

    struct
    {
        char f_id[4];
        char label[15];
    }frame_id_mappings_id3v2__3_4[TOTAL_MAPPINGS_ID3v2__3_4] =
    {
        {"TIT2", "Title"},
        {"TALB", "Album"},
        {"TPE1","Artist"},
        {"TYER","Year"},
        {"TRDC","Year"},
        {"COMM","Comment"},
        {"TCON","Genre"},
    };

    struct
    {
        char f_id[3];
        char label[15];
    }frame_id_mappings_id3v2__2[TOTAL_MAPPINGS_ID3v2__2] =
    {
        {"TT2","Title"},
        {"TAL","Album"},
        {"TOA","Artist"},
        {"TP1","Artist"},
        {"TYE","Year"},
        {"COM","Comment"},
        {"TCO","Genre"}
    };

    // Check in ID3v2_3 and ID3v2_4.
    if (tag_type == ID3v2_3 || tag_type == ID3v2_4)
    {
        for (uint8_t i=0;i<TOTAL_MAPPINGS_ID3v2__3_4;i++)
        {
            if (strncmp(frame_id,frame_id_mappings_id3v2__3_4[i].f_id,4)==0)
            {
                strcpy(display_label,frame_id_mappings_id3v2__3_4[i].label);
                return;
            }
        }

        // If the frame_id is not mapped to anything, display the frame id itself.
        char frame_id_null_terminated[5];
        strncpy(frame_id_null_terminated,frame_id,4);
        frame_id_null_terminated[4] = '\0';
        strncpy(display_label,frame_id_null_terminated,5);
        return;
    }

    // Check in ID3v2_2
    if (tag_type == ID3v2_2)
    {
        for (uint8_t i=0;i<TOTAL_MAPPINGS_ID3v2__2;i++)
        {
            if (strncmp(frame_id,frame_id_mappings_id3v2__2[i].f_id,3)==0)
            {
                strcpy(display_label,frame_id_mappings_id3v2__2[i].label);
                return;
            }
        }

        // If the frame_id is not mapped to anything, display the frame id itself.
        char frame_id_null_terminated[4];
        strncpy(frame_id_null_terminated,frame_id,3);
        frame_id_null_terminated[3] = '\0';
        strncpy(display_label,frame_id_null_terminated,4);
    }

#undef TOTAL_MAPPINGS_ID3v2__3_4
#undef TOTAL_MAPPINGS_ID3v2__2
}

// Calculate the tag size of the ID3v2 metadata.
static uint32_t calculate_id3v2_tag_size(FILE *file)
{
    /*
     The 4 bytes starting from the 6th byte from the beginning of the file comprises tag size. However, they are stored in a
     form in which the first bit of each of those four bytes is 0. Thus, some bit manipulation is required to build the actual
     size that is conveyed by this field.
     */
    if (file == nullptr)
        return 0;

    // Read 4 bytes from the 6th byte starting from the beginning of the file and put the obtained value in 'tag_size_bytes[4]'.
    // If it does not work, return 0.
    fseek(file, 6,SEEK_SET);
    uint8_t tag_size_bytes[4];
    if (fread(tag_size_bytes, 1, 4, file) < 4)
    {
        return 0;
    }

    // The following will build the actual tag size from the four bytes that was extracted in the previous step.
    const uint32_t tag_size = (tag_size_bytes[0] << 21) | (tag_size_bytes[1] << 14) | (tag_size_bytes[2] << 7) |
                              tag_size_bytes[3];

    return tag_size;
}


// Determines if the given file has an id3v2 tag. If so it will return the version of the ID3v2 tag, but if no ID3v2 tag is found it will
// return NOT_ID3v2.
TagType determine_if_id3v2(FILE *file)
{
    if (file == nullptr)
        return INVALID;

    // Read the first four bytes from the file, if that couldn't be read, then it is not ID3v2.
    char S_id3v2[4];
    fseek(file, 0,SEEK_SET);
    if (fread(S_id3v2, 1, 4, file) < 4)
    {
        return NOT_ID3v2;
    }

    // Check if the first three bytes of the first four bytes read has 'I', 'D' , '3'. If so, then check if the fourth byte is one of the following:
    if (S_id3v2[0] == 'I' && S_id3v2[1] == 'D' && S_id3v2[2] == '3')
    {
        switch (S_id3v2[3])
        {
            case 0x02:
                return ID3v2_2;
            case 0x03:
                return ID3v2_3;
            case 0x04:
                return ID3v2_4;
            default:
                return NOT_ID3v2;
        }
    }

    return NOT_ID3v2;
}

// A function to display the attributes in a ID3v2 tag. Invoke this function only after verifying if the file has an ID3v2 tag using
// determine_if_id3v2(...) function.
ErrorType display_attributes_id3v2(FILE *file, const char *filename, TagType tag_type)
{
    if (file == nullptr)
        show_error(ERR_INTERNAL" FILE pointer is null.",true);


    uint32_t C_tag_size = calculate_id3v2_tag_size(file);

    // If the tag size is 0, then there is no metadata to display.
    if (C_tag_size == 0)
    {
        return NO_METADATA_FOUND;
    }

    // Display the filename of the file where the song exists.
    printf("\nFilename: %s", filename);

    // Display the tag version.
    switch (tag_type)
    {
        case ID3v2_2:
            printf("\nTag Type: ID3 v2.2\n");
            break;
        case ID3v2_3:
            printf("\nTag Type: ID3 v2.3\n");
            break;
        case ID3v2_4:
            printf("\nTag Type: ID3 v2.4:\n");
            break;
        default:
            show_error(ERR_INTERNAL" Unknown tag passed to display_attributes_idv2().",true);
    }

    // Place the file pointer right on the first frame.
    if (fseek(file,10,SEEK_SET)!=0)
    {
        return UNEXPECTED_EOF;
    }

    // To read ID3v2_2:
    if (tag_type == ID3v2_2)
    {
        uint32_t bytes_already_read = 0; // A tracker that keeps a count of the bytes read from the file.

        // The 'calculated_tag size' will tell the total number bytes that all frames occupy in the file. So, a variable 'bytes_already_read' will
        // keep track of the number of bytes that have already been read and if this variable exceeds 'tag_size', then stop looping.
        while (bytes_already_read < C_tag_size)
        {
            _Bool unsupported_encoding = false; // If the encoding in the frame data is not supported, set this flag to true.
            /*
             * --- READ THE FRAME ID FROM THE FRAME AND DISPLAY THE RESULTING ATTRIBUTE NAME TO THE USER ----
             */
            char S_frame_id[3]; // The variable to store the id of the current frame.
            char C_display_label[20]; // The variable to store the label that maps to the current frame's id.

            // Read the frame id, if it fails return an error.
            if (fread(S_frame_id, 1, 3, file)<3)
            {
                return UNEXPECTED_EOF;
            }

            // Software that create ID3 tags insert padding bytes at the end of all the frames, so if this padding bytes are detected,
            // this loop must end.
            if (S_frame_id[0]=='\0')
            {
                break;
            }

            bytes_already_read +=3; // Three bytes was read from the frame, so add that to the tracker variable.

            // Find the attribute name from the frame id of the current frame.
            determine_id3v2_display_label(tag_type,S_frame_id,C_display_label);

            // Display the display label to the user.
            printf("%s:", C_display_label);

            /*
             * ---- READ THE FRAME SIZE FROM THE FRAME AND CALCULATE THE ACTUAL SIZE OF THE FRAME DATA ----
             */

            uint8_t S_frame_size[3]; // The variable to store the frame_size ie., the size of the data in this frame, which will be read from the file.
            uint32_t C_frame_size; // The variable in which the final calculated frame size will be held.

            // Read the frame_size from the frame and store it in S_frame_size.
            if (fread(S_frame_size, 1, 3, file)<3)
            {
                return UNEXPECTED_EOF;
            }

            bytes_already_read +=3; // Three bytes were read, so add that to the tracker variable.

            // Calculate the actual frame size from the stored frame size.
            C_frame_size = (S_frame_size[0]<<16) | (S_frame_size[1]<<8) | S_frame_size[2];

            /*
             * ---- READ THE FRAME FLAG AND DETERMINE IF THE CONTENT CAN BE DISPLAYED ----
             */

            // Right after the frame size, the frame flags are placed which is about 1 byte, so:
            uint8_t S_frame_flag; // This is where the encoding flag field is sto

            // The frame flag is just one byte long end tells the encoding used by the frame data. Read this into the
            // 'S_frame_flag'.
            if (fread(&S_frame_flag, 1, 1, file)<1)
            {
                return UNEXPECTED_EOF;
            }

            // If the encoding is:
            // 1. 0x01 : It is UTF16 with BOM, this is not supported, so set the 'unsupported_encoding' to true.
            // 2. 0x02 : It is UTF16BE without BOM, this is not supported, so set the 'unsupported_encoding' to true.
            if (S_frame_flag==0x01 || S_frame_flag==0x02)
            {
                unsupported_encoding = true;
            }

            bytes_already_read+=1;
            C_frame_size-=1;

            /*
             * ---- READ THE FRAME DATA FROM THE FRAME AND DISPLAY TO THE USER ----
             */

            char S_frame_data[C_frame_size+1]; // This variable stores the frame data that will be displayed to the user.

            // Read the frame data from the frame.
            if (fread(S_frame_data,1,C_frame_size,file)< C_frame_size)
            {
                return UNEXPECTED_EOF;
            }

            S_frame_data[C_frame_size] = '\0'; // Place a '\0' at the end of the S_frame_data that was read so that printf can can display it properly.
            bytes_already_read +=C_frame_size; // 'C_frame_size' bytes were read, so add that to the tracker variable.

            // Display the frame's data to the user but show an unsupported encoding error if encoding is not supported.
            if (unsupported_encoding)
            {
                printf("%s\n",INF_UNSUPPORTED_ENCODING);
            }
            else
            {
                printf("%s\n",S_frame_data);
            }
        }
    }

    // To read ID3v2_3 and ID3v2_4:
    if (tag_type == ID3v2_3 || tag_type == ID3v2_4)
    {
        uint32_t bytes_already_read = 0; // A tracker that keeps a count of the bytes read from the file.

        // The 'calculated_tag size' will tell the total number bytes that all frames occupy in the file. So, a variable 'bytes_already_read' will
        // keep track of the number of bytes that have already been read and if this variable exceeds 'tag_size', then stop looping.
        while (bytes_already_read < C_tag_size)
        {
            _Bool unsupported_encoding = false; // If the encoding in the frame data is not supported, set this flag to true.
            /*
             * --- READ THE FRAME ID FROM THE FRAME AND DISPLAY THE RESULTING ATTRIBUTE NAME TO THE USER ----
             */
            char S_frame_id[4]; // The variable to store the id of the current frame.
            char C_display_label[20]; // The variable to store the label that maps to the current frame's id.

            // Read the frame id, if it fails return an error.
            if (fread(S_frame_id, 1, 4, file)<4)
            {
                return UNEXPECTED_EOF;
            }

            // Software that create ID3v2 tags insert padding bytes at the end of all the frames. If this is read, stop by breaking out of the loop.
            if (S_frame_id[0]=='\0')
            {
                break;
            }

            bytes_already_read +=4; // Three bytes was read from the frame, so add that to the tracker variable.

            // Find the attribute name from the frame id of the current frame.
            determine_id3v2_display_label(tag_type,S_frame_id,C_display_label);

            // Display the display label to the user.
            printf("%s:", C_display_label);

            /*
             * ---- READ THE FRAME SIZE FROM THE FRAME AND CALCULATE THE ACTUAL SIZE OF THE FRAME DATA ----
             */

            uint8_t S_frame_size[4]; // The variable to store the frame_size ie., the size of the data in this frame, which will be read from the file.
            uint32_t C_frame_size; // The variable in which the final calculated frame size will be held.

            // Read the frame_size from the frame and store it in S_frame_size.
            if (fread(S_frame_size, 1, 4, file)<4)
            {
                return UNEXPECTED_EOF;
            }

            bytes_already_read +=4; // Three bytes were read, so add that to the tracker variable.

            // Calculate the actual frame size from the stored frame size.
            C_frame_size = (S_frame_size[0]<<24) | (S_frame_size[1]<<16) | (S_frame_size[2]<<8) | S_frame_size[3];

            /*
             * ---- SKIP THE 2 BYTE FRAME FLAGS ----
             */

            // In ID3v2.3 and ID3v2.4, there exist a 2 byte frame flags, which can be skipped.
            if (fseek(file,2,SEEK_CUR)!=0)
            {
                return UNEXPECTED_EOF;
            }

            bytes_already_read +=2;

            /*
             * ---- READ THE ENCODING FLAG AND DETERMINE IF THE CONTENT CAN BE DISPLAYED ----
             */

            // Right after the frame flags, the encoding flag is placed which is about 1 byte, so:
            uint8_t S_frame_flag; // This is where the encoding flag field is stored.

            // The frame flag is just one byte long end tells the encoding used by the frame data. Read this into the
            // 'S_frame_flag'.
            if (fread(&S_frame_flag, 1, 1, file)<1)
            {
                return UNEXPECTED_EOF;
            }

            // If the encoding is:
            // 1. 0x01 : It is UTF16 with BOM, this is not supported, so set 'unsupported_encoding' to true.
            // 2. 0x02 : It is UTF16BE without BOM, this is not supported, so set 'unsupported_encoding' to true.
            if (S_frame_flag==0x01 || S_frame_flag==0x02)
            {
                unsupported_encoding = true;
            }

            bytes_already_read+=1;
            C_frame_size-=1;


            /*
             * ---- READ THE FRAME DATA FROM THE FRAME AND DISPLAY TO THE USER ----
             */

            char S_frame_data[C_frame_size+1]; // This variable stores the frame data that will be displayed to the user.

            // Read the frame data from the frame.
            if (fread(S_frame_data,1,C_frame_size,file)< C_frame_size)
            {
                return UNEXPECTED_EOF;
            }

            S_frame_data[C_frame_size] = '\0'; // Place a '\0' at the end of the S_frame_data that was read so that printf can can display it properly.
            bytes_already_read +=C_frame_size; // 'C_frame_size' bytes were read, so add that to the tracker variable.

            // Display the frame's data to the user but show an unsupported encoding error if encoding is not supported.
            if (unsupported_encoding)
            {
                printf("%s\n",INF_UNSUPPORTED_ENCODING);
            }
            else
            {
                printf("%s\n",S_frame_data);
            }
        }
    }

    return OK;
}