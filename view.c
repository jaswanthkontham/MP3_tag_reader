#include <stdio.h>
#include <string.h>
#include "types.h"
#include <stdlib.h>
int view_tags(Tag_Info *tag_info); //Function prototype for viewing tags
status validate_header(FILE *fptr_music_file) //Function to validate header of mp3 file
{
    char header[4];
    fread(header,sizeof(char),3,fptr_music_file);
    header[3]='\0';
    fseek(fptr_music_file,0,SEEK_SET);
    if(strcmp(header,"ID3")==0)
    {
        return v_success;
    }
    else
    {
        return v_failure;
    }
}
status skip_header(FILE *fptr_music_file) //Function to skip header of mp3 file
{
    if(fseek(fptr_music_file,10,SEEK_SET)!=0) //Seeking 10 bytes from the beginning of file to skip header
    {
        return v_failure;
    }
    return v_success;
}
status read_4bytes_of_tag_view(FILE *fptr_music_file,Tag_Info *tag_info) //Function to read 4 bytes of tag and store it in tag_info structure
{
    char tag[5];
    if(fread(tag,sizeof(char),4,fptr_music_file)!=4) //Reading 4 bytes of tag and checking whether it is successful or not
    {
        return v_failure;
    }
    tag[4]='\0';//Null terminating the tag string
    if(tag[0]=='\0')
    {
        printf("No more tags found\n");
        return v_failure;
    }
    strcpy(tag_info->tag_name,tag); //Copying the tag name to tag_info structure
   // printf("Tag Name: %s\n",tag_info->tag_name);
    return v_success;
}
status read_size(FILE *fptr_music_file,Tag_Info *tag_info) //Function to read size of tag data and store it in tag_info structure
{
    unsigned char size_bytes[4];
    if(fread(size_bytes,sizeof(unsigned char),4,fptr_music_file)!=4) //Reading 4 bytes of size and checking whether it is successful or not
    {
        return v_failure;
    }
    tag_info->sizeof_tag =
    (size_bytes[0] << 24) |
    (size_bytes[1] << 16) |
    (size_bytes[2] << 8)  |
     size_bytes[3]; //Converting the size from big endian to little endian and storing it in tag_info structure
   // printf("Size: %d bytes\n",tag_info->sizeof_tag);
    return v_success;
}
status skip_flag_and_null(FILE *fptr_music_file) //Function to skip flag and null bytes of tag data 
{
    if(fseek(fptr_music_file,2,SEEK_CUR)!=0)
    {
        return v_failure;
    }
    return v_success;
}
status read_tag_data(FILE *fptr_music_file, Tag_Info *tag_info) //Function to read tag data and display it in clean format
{
    char *buffer = malloc(tag_info->sizeof_tag + 1);
    if (!buffer)
        return v_failure;

    if (fread(buffer, 1, tag_info->sizeof_tag, fptr_music_file) != tag_info->sizeof_tag) // Reading tag data and checking whether it is successful or not
    {
        free(buffer); // Free allocated memory before returning
        return v_failure;
    }
    buffer[tag_info->sizeof_tag] = '\0';

    char value[300] = {0};   // final cleaned value to print

    if (strcmp(tag_info->tag_name, "COMM") == 0)
    {
        // COMM: [encoding][lang(3)][desc][\0][actual comment]
        char *comment = buffer + 4;
        comment += strlen(comment) + 1; // Move past description and null terminator
        strncpy(value, comment, sizeof(value) -1);
    }
    else if (tag_info->tag_name[0] == 'T')  
    {
        // Text frame → skip encoding byte
        strncpy(value, buffer + 1, sizeof(value) - 1);
    }
    else
    {
        strncpy(value, buffer, sizeof(value) - 1);
    }

    /* -------- Display in Clean Standard Format -------- */

    if (strcmp(tag_info->tag_name, "TIT2") == 0)
    printf("│ %-12s : %-52s │\n", "Title", value);

    else if (strcmp(tag_info->tag_name, "TPE1") == 0)
        printf("│ %-12s : %-52s │\n", "Artist", value);

    else if (strcmp(tag_info->tag_name, "TALB") == 0)
        printf("│ %-12s : %-52s │\n", "Album", value);

    else if (strcmp(tag_info->tag_name, "TYER") == 0 || strcmp(tag_info->tag_name, "TDRC") == 0)
        printf("│ %-12s : %-52s │\n", "Year", value);

    else if (strcmp(tag_info->tag_name, "TCON") == 0)
        printf("│ %-12s : %-52s │\n", "Genre", value);

    else if (strcmp(tag_info->tag_name, "COMM") == 0)
        printf("│ %-12s : %-52s │\n", "Comment", value);

    else
        printf("│ %-12s : %-52s │\n", tag_info->tag_name, value);
    free(buffer);
    return v_success;
}
int view_tags(Tag_Info *tag_info)
{
   /* skip the 10 byte of header
read 4 bytes of tag
read 4 bytes of size
convert the size(big endian to little endian)
skip the 3 bytes of flag (2 byts of flag+1 bytes of NULL character)
read size-1 bytes of the tag data
)))))
LOOPs this for 6 times

Based on the tag name, change the tag name into output name 
if TIT2 -> print it is as title.*/ 
    
    if(validate_header(tag_info->fptr_music_file)==v_success)
    {
        if(skip_header(tag_info->fptr_music_file)==v_success)
        {
            //printf("Header skipped successfully\n");
        }
        else
        {
            printf("Failed to skip the header\n");
            return 0;
        }    
    }
    else
    {
        printf("Invalid MP3 file\n");
        return 0;
    }
    printf("\n┌──────────────────────── MP3 TAG INFORMATION ────────────────────────┐\n");
    for(int i=0;i<6;i++)
    {
            //printf("Reading tag %d:\n",i+1);
        if(read_4bytes_of_tag_view(tag_info->fptr_music_file,tag_info)==v_success)
        {
            //printf("Tag read successfully\n");
        }
        else
        {
            printf("Failed to read the tag\n");
            return 0;
        }
        if(read_size(tag_info->fptr_music_file,tag_info)==v_success)
        {
        //  printf("Size read successfully\n");
        }
        else
        {
            printf("Failed to read the size\n");
            return 0;
        }
        if(skip_flag_and_null(tag_info->fptr_music_file)==v_success)
        {
        // printf("Flag and null bytes skipped successfully\n");
        }
        else
        {
            printf("Failed to skip flag and null bytes\n");
            return 0;
        }
        
        if(read_tag_data(tag_info->fptr_music_file,tag_info)==v_success)
        {
            //printf("Tag data read successfully\n");
        }
        else
        {
            printf("Failed to read tag data\n");
            return 0;
        }
    }
    printf("└─────────────────────────────────────────────────────────────────────┘\n\n");
    fclose(tag_info->fptr_music_file);
return 0;
}