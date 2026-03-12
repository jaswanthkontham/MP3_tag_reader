/*  
    Name: Kontham Jaswanth Kumar  
    Date: 07/02/2026  

    Description of the Project:
        MP3 Tag Reader & Editor is a C-based console application that reads, displays, 
        and edits metadata (ID3v2 tags) of MP3 audio files without affecting the 
        actual audio content. The project works directly on binary MP3 files and 
        parses structured metadata frames.

        This project supports both viewing and editing operations using command-line 
        arguments and ensures safe file handling by rewriting metadata through a 
        temporary file mechanism.

        The application is implemented using a modular design with separate modules 
        for viewing tags, editing tags, validation, and utility functions, making it 
        easy to maintain and extend.

        Below are the functionalities provided by this project:

        Viewing Tags:
            Accepts an MP3 file as input.  
            Validates file extension and ID3 header signature.  
            Skips the 10-byte ID3 header safely.  
            Iteratively reads metadata frames from the file.  
            Extracts and displays:
                • Song Title (TIT2)  
                • Artist Name (TPE1)  
                • Album Name (TALB)  
                • Year (TYER / TDRC)  
                • Genre (TCON)  
                • Comment (COMM)  
            Cleans frame data by removing encoding bytes and flags.  
            Displays metadata in a formatted table structure.

        Editing Tags:
            Accepts tag option, new value, and MP3 file as input.  
            Validates user input for each tag type (title, artist, album, etc.).  
            Maps user options (-t, -a, -A, -y, -m, -c) to ID3 frame IDs.  
            Reads frames sequentially until the target tag is found.  
            Rewrites only the selected frame while preserving all others.  
            Updates frame size correctly with endian conversion.  
            Writes modified metadata into a temporary file.  
            Copies remaining audio data to maintain original sound integrity.  
            Replaces the original MP3 with the updated file safely.

        Technical Implementation:
            Uses binary file operations (fread, fwrite, fseek).  
            Implements manual endian conversion for frame size handling.  
            Uses dynamic memory allocation for variable-length tag data.  
            Handles structured frame parsing of ID3v2 format.  
            Ensures metadata updates do not corrupt audio stream.

        Security & Validation:
            Prevents processing of non-MP3 files.  
            Verifies ID3 header before parsing frames.  
            Validates input strings (title, artist, year, etc.).  
            Handles file open errors and memory allocation failures safely.

        User Experience:
            Provides color-coded terminal messages.  
            Displays clear help and usage menus.  
            Shows formatted tag output similar to professional tag editors.

        Modular Design:
            main.c        → Command-line handling and program flow  
            view.c        → Tag reading and display logic  
            edit.c        → Tag editing and frame rewriting  
            validate.c    → Input and data validation functions  
            mp3.h         → function declarations  
            types.h       → Status codes and enums  

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "mp3.h"
int view_tags(Tag_Info *tag_info);
int validate_file_extension(const char *filename,Tag_Info *tag_info)
{
    const char *dot = strrchr(filename, '.');
    if(!dot || strcmp(dot, ".mp3") != 0)
    {
        fprintf(stderr, "Invalid file extension. Please provide an MP3 file.\n");
        exit(1);
    }
    return 0;
}
e_status validate_edit_arguments(const char *tag,const char *value,const char *filename)
{
    const char *dot = strrchr(filename, '.');
    if(!dot || strcmp(dot, ".mp3") != 0)
    {
        printf("Invalid file extension. Please provide an MP3 file.\n");
        return e_failure;
    }
    if(strcmp(tag,"-t")!=0 && strcmp(tag,"-a")!=0 && strcmp(tag,"-A")!=0 && strcmp(tag,"-y")!=0 && strcmp(tag,"-m")!=0 && strcmp(tag,"-c")!=0)
    {
        printf("Invalid tag option provided.\n");
        return e_failure;
    }
    return e_success;
}
void display_cmd_help()
{   
   printf("\n");
    printf("┌────────────────────────── ERROR ──────────────────────────┐\n");
    printf("│                Invalid arguments supplied                 │\n");
    printf("├────────────────────────── USAGE ──────────────────────────┤\n");
    printf("│  View Tags :  ./a.out -v <mp3_file>                       │\n");
    printf("│  Edit Tags :  ./a.out -e -t/-a/-A/-m/-y/-c <text> <mp3>   │\n");
    printf("│  Help      :  ./a.out --help                              │\n");
    printf("└───────────────────────────────────────────────────────────┘\n\n");

}
void display_help(void)
{
    printf("\n");
    printf("┌────────────────────────── HELP MENU ──────────────────────────┐\n");
    printf("│  -v   : View MP3 file tag information                         │\n");
    printf("│  -e   : Edit MP3 file tag information                         │\n");
    printf("├──────────────────────── EDIT OPTIONS ─────────────────────────┤\n");
    printf("│   -t  : Edit Song Title                                       │\n");
    printf("│   -a  : Edit Artist Name                                      │\n");
    printf("│   -A  : Edit Album Name                                       │\n");
    printf("│   -y  : Edit Year                                             │\n");
    printf("│   -m  : Edit Genre/Content                                    │\n");
    printf("│   -c  : Edit Comment                                          │\n");
    printf("└───────────────────────────────────────────────────────────────┘\n\n");
}
int main(int argc, char *argv[])
{
    Tag_Info tag_info;
    if(argc<2)
    {
        display_cmd_help();
        return 1;
    }
    else
    {
        if(strcmp(argv[1],"--help")==0)
        {
            display_help();
            return 0;
        }
       else if(strcmp(argv[1],"-v")==0 && argc==3)
        {
            if(validate_file_extension(argv[2], &tag_info) == 0)
            {
                strcpy(tag_info.mp3_file_name, argv[2]);

                tag_info.fptr_music_file = fopen(tag_info.mp3_file_name, "rb");
                if(tag_info.fptr_music_file == NULL)
                {
                    printf("Unable to open file %s\n", tag_info.mp3_file_name);
                    return 1;
                }

                if(view_tags(&tag_info) != 0)
                {
                    printf("Failed to view tags.\n");
                    return 1;
                }
            }
        }

        else if(strcmp(argv[1],"-e")==0 && argc==5)
        {
            char *tag =argv[2];
            char *filename=argv[4];
            char *value=argv[3];
            if(validate_edit_arguments(tag,value,filename)==e_success)
            {
                edit_detail(argv);
            }
            else
            {
                printf("Invalid arguments for editing tag.\n");
                if(strcmp(argv[1],"-e")==0)
                {
                    printf("USAGE: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3musicfilename\n");
                }
                return 1;
            }   
        }
        else 
        {
            display_cmd_help();
            return 1;
        }
    }
    return 0;
}