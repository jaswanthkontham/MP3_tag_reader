#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"
// Text color macros
#define RESET   "\033[0m"
#define BLACK   "\033[0;30m"
#define RED     "\033[0;31m"
#define GREEN   "\033[0;32m"
#define YELLOW  "\033[0;33m"
#define BLUE    "\033[0;34m"
#define MAGENTA "\033[0;35m"
#define CYAN    "\033[0;36m"
#define WHITE   "\033[0;37m"


//Function for selecting tag based on user input
void select_tag(const char* tag,char * ntag)
{
    if(strcmp(tag,"-t")==0)
    {
        strcpy(ntag,"TIT2");
    }
    else if(strcmp(tag,"-y")==0)
    {
        strcpy(ntag,"TYER");
    }
    else if(strcmp(tag,"-A")==0)
    {
        strcpy(ntag,"TALB");
    }
    else if(strcmp(tag,"-a")==0)
    {
        strcpy(ntag,"TPE1");
    }
    else if(strcmp(tag,"-g")==0)
    {
        strcpy(ntag,"TCON");
    }
    else if(strcmp(tag,"-c")==0)
    {
        strcpy(ntag,"COMM");
    }
}
void change_endian(void *data, int size)
{
    unsigned char *bytes = (unsigned char *)data;

    for (int i = 0; i < size / 2; i++)
    {
        unsigned char temp = bytes[i];
        bytes[i] = bytes[size - 1 - i];
        bytes[size - 1 - i] = temp;
    }
}

//Function to rewrite the characters back to original file
void reload_mp3(const char* song)
{
    FILE* fptr1=fopen("temp.mp3","r");
    FILE* fptr2=fopen(song,"w");

    if (fptr1 == NULL || fptr2 == NULL)
    {
        printf(RED"Editing is not possible without file\n"RESET);
        return;
    }

    char ch;
    //Writing to original song with single character one by one
    while(fread(&ch,1,1,fptr1))
    {
        fwrite(&ch,1,1,fptr2);
    }

    fclose(fptr1);
    fclose(fptr2);

}

//Function to edit Tag
void edit_tag(char * argv[])
{
    //Opening both files
    FILE* fptr1=fopen(argv[4],"r");
    FILE* fptr2=fopen("temp.mp3","w");
    //Checking whether files are present or not
    if (fptr1 == NULL || fptr2 == NULL)
    {
        printf(RED"File not found\n"RESET);
        return;
    }

    char head[10];
    char gtag[5];
    //Reading and writing header of file
    fread(head,10,1,fptr1);
    fwrite(head,10,1,fptr2);

    //Selecting which tag to edit
    select_tag(argv[2],gtag);
    gtag[4]='\0';

    //Reading every tag until the required tag using loop
    while(1)
    {
        //Reading the Tagname
        char tag[5];
        char flag[2];
        fread(tag, 4, 1, fptr1);
        tag[4] = '\0';

        //Reading the size of the data in tag
        int size=0;
        fread(&size, 4, 1, fptr1);
        //Changing endian of size
        change_endian(&size,4);
        
        //Reading the flag
        fread(flag,2,1,fptr1);
        
        //Reading the data in the tag
        char info[1024];
        fread(info,size,1,fptr1);

        //Checking whether the tag is the tag to be edited
        if(strcmp(tag,gtag)==0)
        {
            //Writing the tag in new file
            unsigned char enc=0x00;
            fwrite(tag,4,1,fptr2);
            int len=strlen(argv[3]);
            len+=2;
            int n_len=len;
            change_endian(&len,4);

            //Writing the length of new data
            fwrite(&len,4,1,fptr2);

            //Writing the flag in new file
            fwrite(flag,2,1,fptr2);

            //Writing the encoding before data
            fwrite(&enc,1,1,fptr2);

            //Writing the new data 
            fwrite(argv[3],n_len-1,1,fptr2);
            break;
        }
        else
        {
            //Writing the tag and its details in the new files without editing
            fwrite(tag,4,1,fptr2);
            int w_size = size;  
            change_endian(&w_size, 4);  
            fwrite(&w_size, 4, 1, fptr2);
            fwrite(flag,2,1,fptr2);
            fwrite(info,size,1,fptr2);
        }
    }

    //Writing all the remaining data byte by byte 
    char ch;
    while(fread(&ch,1,1,fptr1))
    {
        fwrite(&ch,1,1,fptr2);
    }

    //Closing the files
    fclose(fptr1);
    fclose(fptr2);

    //Re-writing the data to original file with edited values
    reload_mp3(argv[4]);
}

//Function to check whether the user input is valid or not
void edit_detail(char* argv[])
{
    //Validating user input - title
    if(strcmp(argv[2],"-t")==0)
    {
        if(check_track_title(argv[3]))
        {
            edit_tag(argv);
        }
        else
        {
            printf(YELLOW"INVALID TITLE\n"RESET);
        }
    }
    else if(strcmp(argv[2],"-A")==0)//Validating user input - Album
    {
        if(check_album_name(argv[3]))
        {
            edit_tag(argv);
        }
        else
        {
            printf(YELLOW"INVALID ALBUM NAME\n"RESET);
        }
    }
    else if(strcmp(argv[2],"-a")==0)//Validating user input - Artist
    {
        if(check_artist_name(argv[3]))
        {
            edit_tag(argv);
        }
        else
        {
            printf(YELLOW"INVALID ARTIST\n"RESET);
        }
    }
    else if(strcmp(argv[2],"-g")==0)//Validating user input - Genre
    {
        if(check_music_genre(argv[3]))
        {
            edit_tag(argv);
        }
        else
        {
            printf(YELLOW"INVALID GENRE\n"RESET);
        }
    }
    else if(strcmp(argv[2],"-c")==0)//Validating user input - Comment
    {
        if(check_comment_field(argv[3]))
        {
            edit_tag(argv);
        }
        else
        {
            printf(YELLOW"INVALID COMMENT\n"RESET);
        }
    }
    else if(strcmp(argv[2],"-y")==0)//Validating user input - Year
    {
        if(check_release_year(argv[3]))
        {
            edit_tag(argv);
        }
        else
        {
            printf(YELLOW"INVALID YEAR\n"RESET);
        }
    }
    else
    {
        printf(RED"INVALID TAGCODE\n"RESET);
    }
    remove("OG.mp3");          // delete old
    rename("temp.mp3", argv[4]); // rename new to old
}