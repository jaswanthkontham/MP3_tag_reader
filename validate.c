#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mp3.h"
#include <ctype.h>

// Checks whether the provided audio file name is valid
int check_audio_filename(char file_name[])
{
    int idx = 0;
    int name_len = strlen(file_name);

    if ((name_len > 0) && isalpha(file_name[0]))
    {
        int dot_count = 0;
        char extension_part[5];

        while (file_name[idx])   // Iterate through each character of filename
        {
            // Allow only safe filename characters
            if (!((isalnum(file_name[idx])) || (file_name[idx] == '_') || (file_name[idx] == '.') || (file_name[idx] == '-')))
            {
                return 0;
            }

            if (file_name[idx] == '.')
            {
                dot_count++;
                if (dot_count > 1)
                {
                    return 0;
                }

                int total_len = strlen(file_name), ext_index = 0;
                for (int j = idx + 1; j < total_len; j++)  // Extract extension portion
                {
                    extension_part[ext_index] = file_name[j];
                    ext_index++;
                }
                extension_part[ext_index] = '\0';
            }
            idx++;
        }

        if (file_name[name_len - 1] == '.')   // Ensure extension exists
        {
            return 0;
        }

        if (dot_count != 1)   // Ensure exactly one dot exists
        {
            return 0;
        }

        if ((strcmp(extension_part, "mp3") != 0))   // Ensure extension is mp3
        {
            return 0;
        }
    }
    else
    {
        return 0;
    }

    return 1;
}

// Checks if the song title string is valid
int check_track_title(const char * track_name)
{
    int pos = 0;

    if (strlen(track_name) == 0)
    {
        return 0;
    }

    while (track_name[pos])
    {
        // Permit only allowed characters in title
        if (!((isalnum((unsigned char)track_name[pos])) || track_name[pos] == ' ' || track_name[pos] == '.' ||
              track_name[pos] == '_' || track_name[pos] == '-' || track_name[pos] == ':' ||
              track_name[pos] == '/' || track_name[pos] == '(' || track_name[pos] == ')' ||
              track_name[pos] == '#'))
        {
            return 0;
        }
        pos++;
    }

    return 1;
}

// Checks if album text is valid
int check_album_name(const char * album_text)
{
    int pos = 0;

    if (strlen(album_text) == 0)
    {
        return 0;
    }

    while (album_text[pos])
    {
        // Permit only allowed album characters
        if (!((isalnum((unsigned char)album_text[pos])) || album_text[pos] == ' ' || album_text[pos] == '#' ||
              album_text[pos] == '.' || album_text[pos] == '_' || album_text[pos] == '-' ||
              album_text[pos] == ':' || album_text[pos] == '/'))
        {
            return 0;
        }
        pos++;
    }

    return 1;
}

// Checks if artist field is valid
int check_artist_name(const char * artist_text)
{
    int pos = 0;

    if (artist_text[0] == '\0')
    {
        return 0;
    }

    while (artist_text[pos])
    {
        // Only letters and limited symbols allowed
        if (!((isalpha((unsigned char)artist_text[pos])) || artist_text[pos] == ' ' ||
              artist_text[pos] == '.' || artist_text[pos] == ',' || artist_text[pos] == '&'))
        {
            return 0;
        }
        pos++;
    }

    return 1;
}

// Checks if genre text is valid
int check_music_genre(const char * genre_text)
{
    int pos = 0;

    if (genre_text[0] == '\0')
    {
        return 0;
    }

    while (genre_text[pos])
    {
        // Only alphabetic characters and space allowed
        if (!((isalpha((unsigned char)genre_text[pos])) || genre_text[pos] == ' '))
        {
            return 0;
        }
        pos++;
    }

    return 1;
}

// Checks if comment field is valid
int check_comment_field(const char * comment_text)
{
    if (strlen(comment_text) == 0)
    {
        return 0;
    }
    return 1;
}

// Checks if year string is valid
int check_release_year(const char * year_text)
{
    int year_len = strlen(year_text);

    if (year_len != 4)   // Year must be 4 digits
    {
        return 0;
    }

    for (int i = 0; i < year_len; i++)
    {
        if (!(isdigit((unsigned char)year_text[i])))   // Ensure digits only
        {
            return 0;
        }
    }

    return 1;
}
