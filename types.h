#ifndef TYPES_H
#define TYPES_H
#define maximum_Data 100
#define maximum_tag_size 3
typedef enum
{
    v_success,
    v_failure
} status;
typedef struct Tag_Info
{
    char tag_name[10];
    int sizeof_tag;
    char mp3_file_name[30];
    FILE *fptr_music_file;
} Tag_Info;
typedef enum
{
    e_success,
    e_failure
} e_status;
#endif
