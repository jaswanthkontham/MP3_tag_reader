#ifndef MP3_H
#define MP3_H

int check_audio_filename(char file_name[]);
// Validates song title
int check_track_title(const char *track_name);
// Validates album name
int check_album_name(const char *album_text);
// Validates artist name
int check_artist_name(const char *artist_text);
// Validates genre
int check_music_genre(const char *genre_text);
// Validates comment field
int check_comment_field(const char *comment_text);
// Validates year
int check_release_year(const char *year_text);
void view_details(char song[]);
void change_endian(void * ptr,int n);
void help_user();
void edit_detail(char* argv[]);
void edit_tag(char * argv[]);
void reload_mp3(const char* song);
#endif