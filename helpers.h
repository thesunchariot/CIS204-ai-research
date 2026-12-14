#ifndef HELPERS_H
#define HELPERS_H

#include <time.h>

typedef struct {
    char songTitle[100];
    char artistName[100];
    char spotifyID[50];
    time_t lastPlayed;
} Song;

typedef struct {
    char spotifyID[50];
    time_t playedAt;
} ListeningRecord;

void DisplayMenu(void);
int LoadPlaylist(const char *fileName, Song **playlist, int *songCount, int *playlistCapacity);
int LoadListeningHistory(const char *fileName, ListeningRecord **history, int *historyCount, int *historyCapacity);
int AddSong(Song **playlist, int *songCount, int *playlistCapacity, Song newSong);
void FindDuplicates(Song *playlist, int songCount);
void AnalyzeHistory(Song *playlist, int songCount, ListeningRecord *history, int historyCount, time_t cutoffDate);
void DisplayPlaylist(Song *playlist, int songCount);
int SavePlaylist(const char *fileName, Song *playlist, int songCount);
void freeMemory(Song *playlist, ListeningRecord *history);

#endif
