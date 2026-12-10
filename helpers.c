#include "helpers.h"

void DisplayMenu()
{
}

int LoadPlaylist(const char *fileName, Song *playlist, int *songCount, int *capacity)
{
    FILE *file;
    char *json;
    long fileSize;
    char *position;
    int i;

    if (fileName == NULL || playlist == NULL || songCount == NULL || capacity == NULL) {
        return 0;
    }

    file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Error: could not open playlist file \"%s\".\n", fileName);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);
    rewind(file);

    if (fileSize <= 0) {
        fclose(file);
        printf("Error: playlist file is empty.\n");
        return 0;
    }

    json = (char *)malloc((size_t)fileSize + 1);
    if (json == NULL) {
        fclose(file);
        printf("Error: not enough memory to read the playlist file.\n");
        return 0;
    }

    if (fread(json, 1, (size_t)fileSize, file) != (size_t)fileSize) {
        free(json);
        fclose(file);
        printf("Error: could not read the playlist file.\n");
        return 0;
    }
    json[fileSize] = '\0';
    fclose(file);

    position = json;
    i = *songCount;

    while ((position = strstr(position, "\"track_name\"")) != NULL) {
        char *titleKey = position;
        char *artistKey;
        char *uriKey;
        char *titleStart;
        char *artistStart;
        char *uriStart;
        Song song;

        artistKey = strstr(titleKey, "\"artist_name\"");
        uriKey = strstr(titleKey, "\"track_uri\"");
        if (artistKey == NULL || uriKey == NULL) {
            position = titleKey + 1;
            continue;
        }

        titleStart = strchr(titleKey, ':');
        artistStart = strchr(artistKey, ':');
        uriStart = strchr(uriKey, ':');
        if (titleStart == NULL || artistStart == NULL || uriStart == NULL) {
            position = titleKey + 1;
            continue;
        }

        titleStart = strchr(titleStart + 1, '"');
        artistStart = strchr(artistStart + 1, '"');
        uriStart = strchr(uriStart + 1, '"');
        if (titleStart == NULL || artistStart == NULL || uriStart == NULL) {
            position = titleKey + 1;
            continue;
        }

        sscanf(titleStart + 1, "%99[^\"]", song.songTitle);
        sscanf(artistStart + 1, "%99[^\"]", song.artistName);
        sscanf(uriStart + 1, "%49[^\"]", song.spotifyID);

        if (i >= *capacity) {
            int newCapacity = (*capacity == 0) ? 10 : *capacity * 2;
            Song *largerPlaylist =
                (Song *)realloc(playlist, (size_t)newCapacity * sizeof(Song));

            if (largerPlaylist == NULL) {
                free(json);
                printf("Error: not enough memory to grow the playlist array.\n");
                return 0;
            }

            playlist = largerPlaylist;
            *capacity = newCapacity;
        }

        playlist[i] = song;
        i++;

        position = uriStart + 1;
    }

    *songCount = i;
    free(json);
    return 1;
}

int LoadListeningHistory(const char *fileName, ListeningRecord *history, int *historyCount, int *capacity)
{
    FILE *file;
    char *json;
    long fileSize;
    char *position;
    int i;
    struct tm timeParts;

    if (fileName == NULL || history == NULL || historyCount == NULL || capacity == NULL) {
        return 0;
    }

    file = fopen(fileName, "r");
    if (file == NULL) {
        printf("Error: could not open listening-history file \"%s\".\n", fileName);
        return 0;
    }

    fseek(file, 0, SEEK_END);
    fileSize = ftell(file);
    rewind(file);

    if (fileSize <= 0) {
        fclose(file);
        printf("Error: listening-history file is empty.\n");
        return 0;
    }

    json = (char *)malloc((size_t)fileSize + 1);
    if (json == NULL) {
        fclose(file);
        printf("Error: not enough memory to read the listening-history file.\n");
        return 0;
    }

    if (fread(json, 1, (size_t)fileSize, file) != (size_t)fileSize) {
        free(json);
        fclose(file);
        printf("Error: could not read the listening-history file.\n");
        return 0;
    }
    json[fileSize] = '\0';
    fclose(file);

    position = json;
    i = *historyCount;

    while ((position = strstr(position, "\"spotifyTrackUri\"")) != NULL) {
        char *uriKey = position;
        char *timeKey = strstr(uriKey, "\"endTime\"");
        char *uriStart;
        char *timeStart;
        ListeningRecord record;

        if (timeKey == NULL) {
            position = uriKey + 1;
            continue;
        }

        uriStart = strchr(uriKey, ':');
        timeStart = strchr(timeKey, ':');
        if (uriStart == NULL || timeStart == NULL) {
            position = uriKey + 1;
            continue;
        }

        uriStart = strchr(uriStart + 1, '"');
        timeStart = strchr(timeStart + 1, '"');
        if (uriStart == NULL || timeStart == NULL) {
            position = uriKey + 1;
            continue;
        }

        sscanf(uriStart + 1, "%49[^\"]", record.spotifyID);

        memset(&timeParts, 0, sizeof(timeParts));
        if (sscanf(timeStart + 1, "%d-%d-%d %d:%d",
                   &timeParts.tm_year,
                   &timeParts.tm_mon,
                   &timeParts.tm_mday,
                   &timeParts.tm_hour,
                   &timeParts.tm_min) == 5) {
            timeParts.tm_year -= 1900;
            timeParts.tm_mon -= 1;
            timeParts.tm_isdst = -1;
            record.playedAt = mktime(&timeParts);
        } else {
            position = uriStart + 1;
            continue;
        }

        if (i >= *capacity) {
            int newCapacity = (*capacity == 0) ? 10 : *capacity * 2;
            ListeningRecord *largerHistory =
                (ListeningRecord *)realloc(history,
                                           (size_t)newCapacity * sizeof(ListeningRecord));

            if (largerHistory == NULL) {
                free(json);
                printf("Error: not enough memory to grow the listening-history array.\n");
                return 0;
            }

            history = largerHistory;
            *capacity = newCapacity;
        }

        history[i] = record;
        i++;

        position = timeStart + 1;
    }

    *historyCount = i;
    free(json);
    return 1;
}

int AddSong(Song *playlist, int *songCount, int *capacity, Song newSong)
{
    if (playlist == NULL || songCount == NULL || capacity == NULL) {
        return 0;
    }

    if (*songCount < 0) {
        return 0;
    }

    if (*songCount >= *capacity) {
        int newCapacity = (*capacity == 0) ? 10 : *capacity * 2;
        Song *largerPlaylist =
            (Song *)realloc(playlist, (size_t)newCapacity * sizeof(Song));

        if (largerPlaylist == NULL) {
            printf("Error: not enough memory to grow the playlist array.\n");
            return 0;
        }

        playlist = largerPlaylist;
        *capacity = newCapacity;
    }

    playlist[*songCount] = newSong;
    (*songCount)++;
    return 1;
}

void FindDuplicates(Song *playlist, int songCount)
{
    int i;
    int j;
    int duplicatesFound = 0;

    if (playlist == NULL || songCount <= 0) {
        printf("There are no songs in the playlist.\n");
        return;
    }

    for (i = 0; i < songCount; i++) {
        int duplicateLocations = 0;
        int alreadyPrinted = 0;
        int j;

        for (j = 0; j < i; j++) {
            if (strcmp(playlist[i].spotifyID, playlist[j].spotifyID) == 0) {
                alreadyPrinted = 1;
                break;
            }
        }

        if (alreadyPrinted) {
            continue;
        }

        for (j = 0; j < songCount; j++) {
            if (strcmp(playlist[i].spotifyID, playlist[j].spotifyID) == 0) {
                duplicateLocations++;
            }
        }

        if (duplicateLocations > 1) {
            duplicatesFound = 1;

            for (j = 0; j < songCount; j++) {
                if (strcmp(playlist[i].spotifyID, playlist[j].spotifyID) == 0) {
                    printf("Duplicate song at location %d: %s - %s (ID: %s)\n",
                           j + 1,
                           playlist[j].songTitle,
                           playlist[j].artistName,
                           playlist[j].spotifyID);
                }
            }
        }
    }

    if (duplicatesFound == 0) {
        printf("No duplicate songs were found.\n");
    }
}

void AnalyzeHistory(Song *playlist, int songCount, ListeningRecord *history, int historyCount, time_t cutoffDate)
{
    int i;
    int j;
    int recentCount = 0;
    int notPlayedCount = 0;

    if (playlist == NULL || songCount <= 0) {
        printf("There are no songs in the playlist.\n");
        return;
    }

    if (history == NULL || historyCount <= 0) {
        printf("Listening history is empty.\n");
    }

    for (i = 0; i < songCount; i++) {
        int recentlyPlayed = 0;

        for (j = 0; j < historyCount; j++) {
            if (strcmp(playlist[i].spotifyID, history[j].spotifyID) == 0 &&
                history[j].playedAt >= cutoffDate) {
                recentlyPlayed = 1;
                break;
            }
        }

        if (recentlyPlayed) {
            recentCount++;
        } else {
            notPlayedCount++;
            printf("Not played in the last 30 days at location %d: %s - %s\n",
                   i + 1,
                   playlist[i].songTitle,
                   playlist[i].artistName);
        }
    }

    printf("Playlist listening activity summary:\n");
    printf("Recently played: %d\n", recentCount);
    printf("Not played in the last 30 days: %d\n", notPlayedCount);
}

void DisplayPlaylist(Song *playlist, int songCount)
{
    int i;

    if (playlist == NULL || songCount <= 0) {
        printf("There are no songs in the playlist.\n");
        return;
    }

    printf("Playlist songs:\n");
    for (i = 0; i < songCount; i++) {
        printf("%d. %s - %s (ID: %s)\n",
               i + 1,
               playlist[i].songTitle,
               playlist[i].artistName,
               playlist[i].spotifyID);
    }
}

void freeMemory(Song *playlist, ListeningRecord *history)
{
    free(playlist);
    free(history);
}
