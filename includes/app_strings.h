#ifndef MP3_TAG_READER_APP_STRINGS_H
#define MP3_TAG_READER_APP_STRINGS_H

// Errors
#define ERR_ARGS "An argument passed here is not supported. Run the program again with -h for more information."
#define ERR_UNABLE_TO_READ "Unable to read the target file due to : "
#define ERR_NO_TAG_FOUND "No tag was found in this file."
#define ERR_MALFORMED_FRAMES "The frames in this file is not properly formatted."
#define ERR_UNSUPPORTED_ENCODING "The encoding in the tag is not supported by this utility."
#define ERR_INTERNAL "An internal error occured."

#define ERR_FILE_NOT_FOUND "The specified file does not exist."
#define ERR_NO_PERMISSION "Unable to access the file specified due to a permission error."
#define ERR_I_O_ERROR "Unable to read or continue reading due to an I/O error."

// Information
#define INF_NO_METADATA "This file does not have any metadata information."
#define INF_UNSUPPORTED_ENCODING "The encoding use to represent this attribute is not supported."

#endif //MP3_TAG_READER_APP_STRINGS_H
