#ifndef HELPERS_H
#define HELPERS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char songTitle[100];
    char artistName[100];
    char spotifyID[50];
} Song;

typedef struct {
    char spotifyID[50];
    time_t playedAt;
} ListeningRecord;

void DisplayMenu(void);
int LoadPlaylist(const char *fileName, Song *playlist, int *songCount, int *capacity);
int LoadListeningHistory(const char *fileName, ListeningRecord *history, int *historyCount, int *capacity);
int AddSong(Song *playlist, int *songCount, int *capacity, Song newSong);
void FindDuplicates(Song *playlist, int songCount);
void AnalyzeHistory(Song *playlist, int songCount, ListeningRecord *history, int historyCount, time_t cutoffDate);
void DisplayPlaylist(Song *playlist, int songCount);
void freeMemory(Song *playlist, ListeningRecord *history);

#endif
