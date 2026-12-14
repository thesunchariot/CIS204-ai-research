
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

The program will also use a 30-day timeframe to determine which songs haven't been played as much recently.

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
- capacity  **(the capacity of the array)**
- duplicateCount
- recentDate  **(timestamp representing the beginning of the 30-day period)**
- int i
- int j
- playedAt
- time_t

##### Stack and Heap

The stack will contain local variables, loop counters, pointers, and temporary values used inside functions. This will be the volatile memory because these variables only need to exist while the program is running.

The heap will have the playlist array so that the program will be able to add more songs without having to set a fixed maximum playlist size. The program will use malloc() to allocate memory, realloc() to increase the array capacity, and free() to release allocated memory when it is no longer needed. The JSON parsing process may also require additional dynamically allocated memory depending on the library used.

##### Memory Estimate

*This estimate does not account for additional memory used by pointers, arrays, JSON parsing, or other variables.*

- songTitle will be 100 bytes.
- artistName will be 100 bytes.
- spotifyID will be 50 bytes.
- recentDate will be 8 bytes.

- One record: 100 + 100 + 50 + 8 = 258 bytes
- Ten records: (100 + 100 + 50 + 8) x 10 = 2,580 bytes
- One Thousand records: (100 + 100 + 50 + 8) x 1,000 = 258,000 bytes


### 3. Functions Needed

1. void DisplayMenu();  **Displays program options, will be written without the help of AI**
2. int LoadPlaylist(const char *fileName, Song **playlist, int *songCount, int *capacity);  **Loads saved playlist records from the data file**
3. int LoadListeningHistory(const char *fileName, ListeningRecord **history, int *historyCount, int *capacity);  **Loads listening history from the data file**
4. int AddSong(Song **playlist, int *songCount, int *capacity, Song newSong);  **Adds new song and increases array size, changes values through pointers**
5. void FindDuplicates(Song *playlist, int songCount);  **Search function for duplicate songs and identifies their locations**
6. void AnalyzeHistory(Song *playlist, int songCount, ListeningRecord *history, int historyCount, time_t cutoffDate);  **Compares listening history with playlist songs and identifies what songs are played the least, as well as their locations**
7. void DisplayPlaylist(Song *playlist, int songCount);  **Displays current songs in playlist**
8. void freeMemory(Song *playlist, ListeningRecord *history); **Frees the playlist and history memory**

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
1. Display the program menu.
2. Ask the user for the Spotify playlist and listening history file names.
3. Load the required .txt files.
4. Call the appropriate helper functions.
5. Display the analysis results.
6. Save any playlist changes if necessary. 
7. Release allocated memory before exiting.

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
8. Save playlist information.
9. Display playlist information.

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

### 6. Test Plan

| **Test Case** | **Input** | **Expected Ouput** | **Why it matters** |
| ------------- | --------- | ------------------ | ------------------ |
| Normal input | Load a playlist containing 10 songs and listening history | All songs are loaded and the playlist analysis is displayed | Confirms that program can process data |
| Boundary value | Load a playlist containing 0 songs | A message indicating that the playlist is empty | Confirms the program can handle an empty playlist correctly |
| Invalid input | Enter a file name that does not exist | An error message will display and the program will continue to run | Checks that an invalid input does not crash the program |
| Empty list search | Attempt to search for duplicates in an empty playlist | A message saying there are no songs | Confirms the program can handle searching an empty playlist correctly |
| Array growth | Load a playlist that exceeds the array capacity | The array grows and new songs are stored correctly | Tests dynamic memory allocation and `realloc()` |
| Save and reload | Load playlist, quit, restart, and load it again | Previously saved records appear correctly | Confirms that playlist persistence works |
| Duplicate songs | Load a playlist where the same Spotify track ID appears multiple times | The program identifies the duplicate songs and displays their playlist locations | Confirms the program identifies duplicate songs |


### 7. Research Plan

I will first develop the basic structure of the program myself, including the main function, menu, and Song struct. If I run into problems, I can ask AI to explain what is wrong and provide examples of how to correct them. I will also use AI to help me understand how to read Spotify playlist and listening history information from tab-separated text files and extract the information needed for my program.

When working with dynamic memory, I plan to ask AI for explanations of how malloc(), realloc(), and free() work together. This will help me understand how to grow the playlist and listening history arrays without causing memory leaks or accessing invalid memory locations.

I will also use AI to learn how timestamps work in C and how to compare listening dates. This is important because my program will identify songs that have not been played within the last 30 days instead of relying on lifetime play counts. I will need to understand how to convert timestamps into time_t values that C can compare.

I will not rely on AI to write the entire program for me. I want to make sure I understand the code and can explain how each function works. I will test the suggestions AI provides and compare the results with my expected output. If something does not work, I will troubleshoot it and make corrections.

##### Example Prompts
1. How can I convert Spotify listening timestamps into time_t values and determine if a song was played within the last 30 days?
2. Can you explain how to use realloc() to increase the size of an array of structs in C?
3. How do I compare Spotify track IDs in C to identify duplicate songs?
