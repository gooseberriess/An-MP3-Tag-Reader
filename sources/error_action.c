#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>

#include "MP3_Tag_Scanner.h"
#include "app_strings.h"

void show_error(const char *error_message, _Bool is_fatal)
{
    printf("FATAL ERROR: %s",error_message);
    fflush(stdout);

    if (is_fatal)
    {
        exit(1);
    }
}

static char *check_if_file_sys_error()
{
    switch (errno)
    {
        case ENOENT: // No such file or directory.
            return ERR_FILE_NOT_FOUND;
        case EACCES: // Permission was denied.
            return ERR_NO_PERMISSION;
        case EIO: // File could not be accessed due to some system issue.
            return ERR_I_O_ERROR;
        default: // The error could not be determined.
            return "Unknown";
    }
}

void check_error(ErrorType error_type)
{
    printf("\n");
    switch (error_type)
    {
        // If a file system error occurs, check what caused the error using 'check_if_file_sys_error()'. If it returns anything other than
        // "Unknown", call show_error using that return value, which will in-turn display the error. If "Unknown" is returned, show that "An
        // unknown error occurred while attempting to read the specified file.".
        case FILE_SYSTEM_ERR: {
            char err[500];
            strcpy(err,check_if_file_sys_error());
            if (strcmp(err,"Unknown")==0)
                strcpy(err,"An unknown error occurred while attempting to read the specified file.");
            show_error(err,true);
            break;
        }

        case NO_TAG_FOUND:
            show_error(ERR_NO_TAG_FOUND,true);
            break;

        // If the file could not be read at the time it was being read, check what the error was using 'check_if_file_sys_error()'.
        // If it returns "Unknown", call 'show_error()' with ERR_MALFORMED_FRAMES, otherwise, call 'show_error()' using whatever value
        // was returned by that function.
        case UNEXPECTED_EOF: {
            char err[500];
            strcpy(err,check_if_file_sys_error());
            if (strcmp(err,"Unknown")==0)
                strcpy(err,ERR_MALFORMED_FRAMES);
            show_error(err,true);
            break;
        }
        case UNSUPPORTED_CHARACTER_ENCODING:
            show_error(ERR_UNSUPPORTED_ENCODING,true);
            break;

        case NO_METADATA_FOUND:
            printf("\n"INF_NO_METADATA);
            break;

        default:
        case OK:
            printf("----DONE----");
            break;
    }
}