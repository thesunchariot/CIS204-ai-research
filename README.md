
# playlist-data
*This program is the final project for CIS204.*

### 1. Program Purpose

The purpose of this program is to organize the user's song playlist.

The user will be able to enter their song playlist data, then it will output various information about the playlist. This is useful because if the playlist is messy, this will help clean it up.

**Program compatible only with Spotify**

The program will use Spotify playlist and listening history information that has been exported or formatted into .txt files. It will not directly connect to Spotify.

### 2. Input, Output, and Memory Management

##### Inputs
-  A .txt file with the playlist information.
-  A .txt file with the user's standard listening history.
-  A program-owned .txt file containing previously saved playlist records.

The program will also use a 30-day time frame to determine which songs haven't been played as much recently.

When the program starts, it will first attempt to load previously saved playlist records from playlist-data.txt. If no saved file exists, the user can load an initial playlist from another .txt file.

##### Outputs
- Total number of songs in the selected playlist.
- Total number of duplicate songs.
- The locations of duplicate songs in the playlist.
- Songs not played in the last 30 days.
- The locations of the duplicate songs in the playlist.
- Playlist listening activity summary.

The program will identify duplicate songs by the Spotify track ID, and identify less-played songs if they do not appear in the listening history (based on timestamps rather than overall lifetime play counts) within the last 30 days. 

##### Variables
- fileName
- songTitle
- artistName
- spotifyID
- lastPlayed
- newSong
- playlist
- history
- historyCount
- songCount
- playlistCapacity **(capacity of the playlist array)**
- historyCapacity **(capacity of the listening history array)**
- duplicateCount
- recentDate  **(timestamp representing the beginning of the 30-day period)**
- int i
- int j
- playedAt
- time_t

##### Stack and Heap

The stack will contain local variables, loop counters, pointers, and temporary values used inside functions. These variables will only need to exist while the program is running.

The heap will contain the dynamically allocated playlist and listening history arrays. This will allow the program to store different amounts of songs and listening records without setting a fixed maximum size.

The program will use malloc() to allocate memory, realloc() to increase array capacity when necessary, and free() to release allocated memory when it is no longer needed.

The playlist and listening history arrays will each have their own capacity variable so they can grow independently.

##### Memory Estimate

*This estimate does not account for additional memory used by pointers, array capacity, struct padding, or other variables.*

- songTitle will be 100 bytes.
- artistName will be 100 bytes.
- spotifyID will be 50 bytes.
- recentDate will be 8 bytes.

- One record: 100 + 100 + 50 + 8 = 258 bytes
- Ten records: (100 + 100 + 50 + 8) x 10 = 2,580 bytes
- One Thousand records: (100 + 100 + 50 + 8) x 1,000 = 258,000 bytes


### 3. Functions Needed

1. void DisplayMenu(); **Displays program options.**
2. int LoadPlaylist(const char *fileName, Song **playlist, int *songCount, int *playlistCapacity); **Loads previously saved playlist records from the program's data file and dynamically increases array capacity when necessary.**
3. int LoadListeningHistory(const char *fileName, ListeningRecord **history, int *historyCount, int *historyCapacity); **Loads listening history records from the text file and dynamically increases array capacity when necessary.**
4. int AddSong(Song **playlist, int *songCount, int *playlistCapacity, Song newSong); **Adds a new song and increases array size when necessary. Changes the original array pointer through a double pointer.**
5. void FindDuplicates(Song *playlist, int songCount); **Search function for duplicate songs and identifies their locations. This function will be written without AI and will use loops to compare playlist records.**
6. void AnalyzeHistory(Song *playlist, int songCount, ListeningRecord *history, int historyCount, time_t cutoffDate); **Compares listening history with playlist songs and identifies songs that have not been played within the last 30 days, including their playlist locations. Updates each song's lastPlayed value using its most recent listening timestamp.**
7. void DisplayPlaylist(Song *playlist, int songCount); **Displays current songs in the playlist.**
8. int SavePlaylist(const char *fileName, Song *playlist, int songCount); **Saves playlist records to the program's data file when the user quits so they can be loaded again when the program starts.**
9. void freeMemory(Song *playlist, ListeningRecord *history); **Frees the dynamically allocated playlist and history memory**

### 4. Data Structures

This program uses a Song struct and a ListeningRecord struct to represent each song and the listening history for the selected playlist.

##### Song

> `typedef struct {`
> 
>   `char songTitle[100];`
> 
>   `char artistName[100];`
>
>   `char spotifyID[50]`
>
>   `time_t lastPlayed;`
> 
> `} Song;`

##### ListeningRecord

> `typedef struct {`
>
>   `char spotifyID[50];`
>
>   `time_t playedAt;`
>
> `} ListeningRecord;`

The records will be stored in a dynamically growing array. This is because the playlist could have any amount of number of songs. I'll use `realloc()` to increase the array capacity. 
A linked list may be better if there are frequent insertions and deletions to the playlist, such as the creation of a playlist.


### 5. File Responsibilities

##### main.c
This file will contain the main function as well as control the whole program. 
1. Initialize the playlist and listening history pointers and their capacity variables.
2. Load previously saved playlist records from playlist-data.txt when the program starts.
3. If no saved playlist exists, ask the user for an initial playlist file.
4. Ask the user for the listening history file name.
5. Display the program menu.
6. Call the appropriate helper functions.
7. Display the analysis results.
8. Save the playlist to playlist-data.txt when the user quits.
9. Release allocated memory before exiting.

##### helpers.h
1. Song struct definition.
2. ListeningRecord struct definition.
3. Required library includes.
4. Function declarations for the helper functions.

##### helpers.c 
1. Read Spotify data from .txt files.
2. Load playlist records.
3. Load listening history records.
4. Manage dynamic memory.
5. Search for duplicate songs.
6. Compare timestamps.
7. Identify songs not played within the last 30 days.
8. Update the most recent listening timestamp for each song.
9. Save playlist information.
10. Display playlist information.

##### Data Files

###### Playlist.txt
This file will contain information about the playlist songs including track title, artist name, and track ID in three tab-separated fields. 

>   SongTitle    ArtistName    SpotifyID
>
> Mother    Danzig    7txxAtOMwLLnQTpKeBL6bp
>
> Bohemian Rhapsody    Queen    7tFiyTwD0nx5a1eklYtX2J
>
> Blinding Lights    The Weeknd    0VjIjW4GlUZAMYd2vXMi3b

###### ListeningHistory.txt
This file will contain the listening history and the program will use the track ID and timestamp in two tab-separated fields. 

> SpotifyID    Timestamp
>
> 7tFiyTwD0nx5a1eklYtX2J    1796135400
>
> 0VjIjW4GlUZAMYd2vXMi3b    1796139000
>
> 7txxAtOMwLLnQTpKeBL6bp    1796221800

The timestamps will be stored as Unix timestamps (the number of seconds since January 1, 1970). This allows the program to convert and compare dates using C's time_t data type.

The listening history can contain multiple records for the same song because each record represents a separate listening event. The program will use the most recent timestamp when determining whether a song has been played within the last 30 days.

##### playlist-data.txt
This is the program's own data file. It will store the playlist records so they are not lost when the program closes. It will contain four tab-separated fields. 

> SongTitle    ArtistName    SpotifyID    LastPlayed
>
> Mother    Danzig    7txxAtOMwLLnQTpKeBL6bp    1796221800
>
> Bohemian Rhapsody    Queen    7tFiyTwD0nx5a1eklYtX2J    1796135400
>
> Blinding Lights    The Weeknd    0VjIjW4GlUZAMYd2vXMi3b    1796139000

### 6. Test Plan

| **Test Case** | **Input** | **Expected Ouput** | **Why it matters** | **Test Results** |
| ------------- | --------- | ------------------ | ------------------ | ---------------- |
| Normal input | `test_playlist_normal.txt` and `test_history_normal.txt` containing 10 songs and their listening history. | All songs are loaded and the playlist analysis is displayed | Confirms that program can process data | <span style="color:green">Passed</span> |
| Boundary value | `test_playlist_empty.txt` | A message indicating that the playlist is empty | Confirms the program can handle an empty playlist correctly | <span style="color:red">Failed</span> |
| Invalid input | Enter a file name that does not exist | An error message will display and the program will continue to run | Checks that an invalid input does not crash the program | <span style="color:green">Passed</span> |
| Empty list search | `test_playlist_empty.txt` | A message saying there are no songs | Confirms the program can handle searching an empty playlist correctly | <span style="color:red">Failed</span> |
| Array growth | `test_playlist_large.txt` containing more songs than the initial array capacity. | The array grows and new songs are stored correctly | Tests dynamic memory allocation and `realloc()` | <span style="color:red">Failed</span> |
| Save and reload | `test_playlist_normal.txt`, followed by saving to `playlist-data.txt`. Restart the program. | Previously saved records appear correctly | Confirms that playlist persistence works | <span style="color:green">Passed</span> |
| Duplicate songs | `test_playlist_duplicates.txt` containing multiple occurrences of the same Spotify track ID. | The program identifies the duplicate songs and displays their playlist locations | Confirms the program identifies duplicate songs | <span style="color:green">Passed</span> |
| Songs not played in 30 days | `test_playlist_normal.txt` and `test_history_normal.txt`, containing songs with recent timestamps and timestamps older than 30 days. | The program identifies songs that have not been played within the last 30 days and displays their playlist locations. | Confirms timestamp comparisons work correctly. | <span style="color:green">Passed</span> |



### 7. Research Plan

I will first develop the basic structure of the program myself, including the main function, menu, and Song struct. If I run into problems, I can ask AI to explain what is wrong and provide examples of how to correct them. I will also use AI to help me understand how to read Spotify playlist and listening history information from tab-separated text files and extract the information needed for my program.

When working with dynamic memory, I plan to ask AI for explanations of how `malloc()`, `realloc()`, and `free()` work together. This will help me understand how to grow the playlist and listening history arrays without causing memory leaks or accessing invalid memory locations.

I will also use AI to learn how timestamps work in C and how to compare listening dates. This is important because my program will identify songs that have not been played within the last 30 days instead of relying on lifetime play counts. I will need to understand how to convert timestamps into `time_t` values that C can compare.

I will not rely on AI to write the entire program for me. I want to make sure I understand the code and can explain how each function works. I will test the suggestions AI provides and compare the results with my expected output. If something does not work, I will troubleshoot it and make corrections.

##### Example Prompts
1. How can I convert Spotify listening timestamps into `time_t` values and determine if a song was played within the last 30 days?
2. Can you explain how to use `realloc()` to increase the size of an array of structs in C?
3. How do I compare Spotify track IDs in C to identify duplicate songs?
4. How can I read multiple listening records for the same song and find the most recent timestamp?
