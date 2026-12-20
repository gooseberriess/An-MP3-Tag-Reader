#include<stdio.h>
#include<string.h>
#include<getopt.h>

#include "MP3_Tag_Reader.h"

DecisionInfo examine_parameters(int argc, char *argv[])
{
    DecisionInfo dec_info =
    {
        .action =  ERROR,
        .tag_field = NONE,
        .tag_data = "",
        .filename = "",
    };

    opterr = 0;

    // If the arguments are less than 2, then the user has not passed enough arguments
    if (argc < 2)
    {
        return dec_info;
    }

    struct option long_options_list[] =
    {
        {"t",required_argument,nullptr,'t'},
        {"T",required_argument,nullptr,'T'},
        {"a",required_argument,nullptr,'a'},
        {"A",required_argument,nullptr,'A'},
        {"y",required_argument,nullptr,'y'},
        {"c",required_argument,nullptr,'c'},
        {"g",required_argument,nullptr,'g'},
        {"h",no_argument,nullptr,'h'},
        {"v",no_argument,nullptr,'v'},
        {"help",no_argument,nullptr,'h'},
        {nullptr,0,nullptr,0}
    };


    // Traverse through all options in *argv[] and determine what means.
    int opt;
    while ((opt = getopt_long_only(argc,argv,"",long_options_list,nullptr)) != -1)
    {
        switch (opt)
        {
            case 't':
                dec_info.action = MODIFIER;
                dec_info.tag_field = TITLE;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
                break;
            case 'T':
                dec_info.action = MODIFIER;
                dec_info.tag_field = TRACK;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
                break;
            case 'a':
                dec_info.action = MODIFIER;
                dec_info.tag_field = ARTIST;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
                break;
            case 'A':
                dec_info.action = MODIFIER;
                dec_info.tag_field = ALBUM;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
                break;
            case 'y':
                dec_info.action = MODIFIER;
                dec_info.tag_field = YEAR;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
                break;
            case 'c':
                dec_info.action = MODIFIER;
                dec_info.tag_field = COMMENT;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
                break;
            case 'g':
                dec_info.action = MODIFIER;
                dec_info.tag_field = GENRE;
                strncpy(dec_info.tag_data,optarg,TAG_DATA_SIZE);
            case 'h':
                dec_info.action = HELP;
                dec_info.tag_field = NONE;
                break;
            case 'v':
                dec_info.action = VERSION;
                dec_info.tag_field = NONE;
                break;
            case '?':
            default:
                dec_info.action = ERROR;
                dec_info.tag_field = NONE;
                return dec_info;
        }
    }

    // If there any more arguments other than the flags, the getopt_long_only() function places it after the flags,
    // so check if there are such flags. If so, copy the first string so encountered as filename.
    if (optind < argc)
    {
        strncpy(dec_info.filename,argv[optind],FILENAME_MAX);
        dec_info.action = SCANNER;
    }

    return dec_info;
}