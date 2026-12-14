#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void DisplayMenu(void)
{
    printf("\nPlaylist Data Menu\n");
    printf("1. Display playlist\n");
    printf("2. Find duplicate songs\n");
    printf("3. Analyze listening history\n");
    printf("4. Add a song\n");
    printf("5. Quit\n");
}

int LoadPlaylist(const char *fileName, Song **playlist, int *songCount, int *playlistCapacity)
{
    FILE *file = fopen(fileName, "r");
    char line[512];

    if (file == NULL)
    {
        printf("Error: could not open playlist file '%s'.\n", fileName);
        return 0;
    }

    *songCount = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        char *fields[4];
        int fieldCount = 1;
        char *field = line;
        int i;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
        {
            continue;
        }

        fields[0] = field;

        for (i = 1; i < 4; i++)
        {
            char *tab = strchr(field, '\t');

            if (tab == NULL)
            {
                break;
            }

            *tab = '\0';
            field = tab + 1;
            fields[i] = field;
            fieldCount++;
        }

        for (i = 0; i < fieldCount; i++)
        {
            char *end;

            while (fields[i][0] == ' ')
            {
                fields[i]++;
            }

            end = fields[i] + strlen(fields[i]);
            while (end > fields[i] && end[-1] == ' ')
            {
                end--;
            }
            *end = '\0';
        }

        if (fieldCount == 0 || strcmp(fields[0], "SongTitle") == 0)
        {
            continue;
        }

        if (fieldCount < 3)
        {
            printf("Warning: skipped an invalid playlist record.\n");
            continue;
        }

        if (*songCount >= *playlistCapacity)
        {
            int newCapacity = (*playlistCapacity == 0) ? 10 : (*playlistCapacity * 2);
            Song *newPlaylist = realloc(*playlist, (size_t)newCapacity * sizeof(Song));

            if (newPlaylist == NULL)
            {
                printf("Error: unable to allocate memory for the playlist.\n");
                fclose(file);
                return 0;
            }

            *playlist = newPlaylist;
            *playlistCapacity = newCapacity;
        }

        Song song;
        memset(&song, 0, sizeof(song));

        strncpy(song.songTitle, fields[0], sizeof(song.songTitle) - 1);
        strncpy(song.artistName, fields[1], sizeof(song.artistName) - 1);
        strncpy(song.spotifyID, fields[2], sizeof(song.spotifyID) - 1);

        if (fieldCount == 4)
        {
            char *end;
            song.lastPlayed = (time_t)strtoll(fields[3], &end, 10);
            if (end == fields[3])
            {
                song.lastPlayed = (time_t)0;
            }
        }
        else
        {
            song.lastPlayed = (time_t)0;
        }

        (*playlist)[*songCount] = song;
        (*songCount)++;
    }

    fclose(file);
    return 1;
}

int LoadListeningHistory(const char *fileName, ListeningRecord **history, int *historyCount, int *historyCapacity)
{
    FILE *file = fopen(fileName, "r");
    char line[256];

    if (file == NULL)
    {
        printf("Error: could not open listening history file '%s'.\n", fileName);
        return 0;
    }

    *historyCount = 0;

    while (fgets(line, sizeof(line), file) != NULL)
    {
        char spotifyID[50];
        char *timestampText;
        char *tab;
        char *end;
        long long timestampValue;
        time_t playedAt;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')
        {
            continue;
        }

        if (strncmp(line, "SpotifyID", 9) == 0)
        {
            continue;
        }

        tab = strchr(line, '\t');
        if (tab == NULL)
        {
            printf("Warning: skipped a listening history record with an invalid timestamp.\n");
            continue;
        }

        *tab = '\0';
        timestampText = tab + 1;

        strncpy(spotifyID, line, sizeof(spotifyID) - 1);
        spotifyID[sizeof(spotifyID) - 1] = '\0';

        timestampValue = strtoll(timestampText, &end, 10);
        if (end == timestampText)
        {
            printf("Error: '%s' is not a valid listening history file; expected a Spotify ID and timestamp separated by a tab.\n",
                   fileName);
            fclose(file);
            *historyCount = 0;
            return 0;
        }

        while (*end == ' ' || *end == '\t')
        {
            end++;
        }
        if (*end != '\0')
        {
            printf("Error: '%s' contains an invalid listening history timestamp.\n", fileName);
            fclose(file);
            *historyCount = 0;
            return 0;
        }

        playedAt = (time_t)timestampValue;

        if (*historyCount >= *historyCapacity)
        {
            int newCapacity = (*historyCapacity == 0) ? 10 : (*historyCapacity * 2);
            ListeningRecord *newHistory = realloc(*history, (size_t)newCapacity * sizeof(ListeningRecord));

            if (newHistory == NULL)
            {
                printf("Error: unable to allocate memory for listening history.\n");
                fclose(file);
                return 0;
            }

            *history = newHistory;
            *historyCapacity = newCapacity;
        }

        ListeningRecord record;
        memset(&record, 0, sizeof(record));
        strncpy(record.spotifyID, spotifyID, sizeof(record.spotifyID) - 1);
        record.playedAt = playedAt;

        (*history)[*historyCount] = record;
        (*historyCount)++;
    }

    fclose(file);
    return 1;
}

int AddSong(Song **playlist, int *songCount, int *playlistCapacity, Song newSong)
{
    if (*songCount >= *playlistCapacity)
    {
        int newCapacity = (*playlistCapacity == 0) ? 10 : (*playlistCapacity * 2);
        Song *newPlaylist = realloc(*playlist, (size_t)newCapacity * sizeof(Song));

        if (newPlaylist == NULL)
        {
            printf("Error: unable to allocate memory for the playlist.\n");
            return 0;
        }

        *playlist = newPlaylist;
        *playlistCapacity = newCapacity;
    }

    (*playlist)[*songCount] = newSong;
    (*songCount)++;
    return 1;
}

// WRITTEN WITHOUT AI
void FindDuplicates(Song *playlist, int songCount)
{
    // Declaring variables
    int i;
    int j;
    int k;
    int duplicates = 0;
    int found = 0;
    int alreadyPrinted = 0;


    // Check if the playlist is empty
    if (songCount == 0) {
        printf("This playlist is empty.\n");
    }

    // Locate duplicate songs and locations
    for (i = 0; i < songCount; ++i) {
        for (j = i + 1; j < songCount; ++j) {
            if (strcmp(playlist[i].spotifyID, playlist[j].spotifyID) == 0) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            // Make sure repeats are not printed 
            for (k = 0; k < i; ++k) {
                if (strcmp(playlist[i].spotifyID, playlist[k].spotifyID) == 0) {
                    alreadyPrinted = 1;
                    break;
                }
            }
            // Print the duplicate songs and locations
            if (alreadyPrinted == 0) {
                printf("Duplicate song: %s\n", playlist[i].songTitle);
                printf("Locations: ");
                for (k = 0; k < songCount; ++k) {
                    if (strcmp(playlist[i].spotifyID, playlist[k].spotifyID) == 0) {
                        printf("%d", k + 1);
                    }
                }
                printf("\n");
                ++duplicates;
            }
        }
    }
    // Output total duplicate groups
    printf("Total duplicate groups: %d\n", duplicates);
}

void AnalyzeHistory(Song *playlist, int songCount, ListeningRecord *history, int historyCount, time_t cutoffDate)
{
    int i;
    int foundInactiveSong = 0;

    if (songCount == 0)
    {
        printf("There are no songs to analyze.\n");
        return;
    }

    printf("\nSongs not played within the last 30 days:\n");

    for (i = 0; i < songCount; i++)
    {
        time_t mostRecent = (time_t)0;
        int j;

        for (j = 0; j < historyCount; j++)
        {
            if (strcmp(playlist[i].spotifyID, history[j].spotifyID) == 0 &&
                history[j].playedAt > mostRecent)
            {
                mostRecent = history[j].playedAt;
            }
        }

        playlist[i].lastPlayed = mostRecent;

        if (mostRecent == (time_t)0 || mostRecent < cutoffDate)
        {
            printf("%d. %s by %s (Spotify ID: %s)\n",
                   i + 1,
                   playlist[i].songTitle,
                   playlist[i].artistName,
                   playlist[i].spotifyID);
            foundInactiveSong = 1;
        }
    }

    if (!foundInactiveSong)
    {
        
        printf("No songs are outside the 30-day period.\n");
    }
}

void DisplayPlaylist(Song *playlist, int songCount)
{
    int i;

    if (songCount == 0)
    {
        printf("The playlist is empty.\n");
        return;
    }

    printf("\nCurrent Playlist:\n");

    for (i = 0; i < songCount; i++)
    {
        printf("%d. %s - %s (Spotify ID: %s, Last played: %lld)\n",
               i + 1,
               playlist[i].songTitle,
               playlist[i].artistName,
               playlist[i].spotifyID,
               (long long)playlist[i].lastPlayed);
    }
}

int SavePlaylist(const char *fileName, Song *playlist, int songCount)
{
    FILE *file = fopen(fileName, "w");
    int i;

    if (file == NULL)
    {
        printf("Error: could not save playlist to '%s'.\n", fileName);
        return 0;
    }

    fprintf(file, "SongTitle\tArtistName\tSpotifyID\tLastPlayed\n");

    for (i = 0; i < songCount; i++)
    {
        fprintf(file, "%s\t%s\t%s\t%lld\n",
                playlist[i].songTitle,
                playlist[i].artistName,
                playlist[i].spotifyID,
                (long long)playlist[i].lastPlayed);
    }

    fclose(file);
    return 1;
}

void freeMemory(Song *playlist, ListeningRecord *history)
{
    free(playlist);
    free(history);
}
