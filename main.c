#include "helpers.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

void RemoveNewline(char *text)
{
    text[strcspn(text, "\n")] = '\0';
}

int main(void)
{
    // WRITTEN WITHOUT AI

    // Declare variables
    Song *playlist = NULL;
    ListeningRecord *history = NULL;
    int songCount = 0;
    int historyCount = 0;
    int playlistCapacity = 0;
    int historyCapacity = 0;
    int menuOption;
    char playlistFile[100];
    char historyFile[100];
    Song newSong;
    time_t recentDate;
    
    // Calculate cutoff date
    recentDate = time(NULL) - (30 * 24 * 60 * 60);

    // Load saved playlist
    if (!LoadPlaylist("playlist-data.txt", &playlist, &songCount, &playlistCapacity) || songCount == 0) {
        printf("Enter the playlist file's name: ");
        fgets(playlistFile, sizeof(playlistFile), stdin);
        RemoveNewline(playlistFile);
        // Check if playlist can be loaded
        while (!LoadPlaylist(playlistFile, &playlist, &songCount, &playlistCapacity)) {
            printf("Couldn't load playlist.\n");
            printf("Enter the playlist file's name: ");
            fgets(playlistFile, sizeof(playlistFile), stdin);
            RemoveNewline(playlistFile);
        }
    }

    if (songCount == 0) {
        printf("The playlist is empty.\n");
    }

    // Load listening history
    printf("Enter the listening history file's name: ");
    fgets(historyFile, sizeof(historyFile), stdin);
    RemoveNewline(historyFile);
    // Check if listening history can be loaded
    while (!LoadListeningHistory(historyFile, &history, &historyCount, &historyCapacity)) {
        printf("Couldn't load listening history.\n");
        printf("Enter the listening history file's name: ");
        if (fgets(historyFile, sizeof(historyFile), stdin) == NULL) {
            freeMemory(playlist, history);
            return 1;
        }
        RemoveNewline(historyFile);
    }

    // MAIN MENU

    do {
        DisplayMenu();

        printf("Enter option: ");
        scanf("%d", &menuOption);

        // Switch statement 
        switch (menuOption) {
            case 1: 
                DisplayPlaylist(playlist, songCount);
                break;
            case 2:
                FindDuplicates(playlist, songCount);
                break;
            case 3:
                AnalyzeHistory(playlist, songCount, history, historyCount, recentDate);
                break;
            case 4:
                // Prompt for song title
                printf("Enter song title: ");
                getchar();
                fgets(newSong.songTitle, sizeof(newSong.songTitle), stdin);
                RemoveNewline(newSong.songTitle);
                // Prompt for artist name
                printf("Enter the artist's name: ");
                fgets(newSong.artistName, sizeof(newSong.artistName), stdin);
                RemoveNewline(newSong.artistName);
                // Prompt for Spotify ID
                printf("Enter the Spotify ID number: ");
                fgets(newSong.spotifyID, sizeof(newSong.spotifyID), stdin);
                RemoveNewline(newSong.spotifyID);
                
                newSong.lastPlayed = 0;

                // Add the new song to playlist
                if (AddSong(&playlist, &songCount, &playlistCapacity, newSong)) {
                    printf("Song saved successfully!\n");
                } else {
                    printf("Couldn't save new song.\n");
                }
                break;
            case 5: 
                printf("Exiting program.\n");
                break;
            default:
                printf("Invalid option. Pick again: ");
        }
    } while (menuOption != 5);

    // Save playlist
    if (SavePlaylist("playlist-data.txt", playlist, songCount)) {
        printf("Playlist saved successfully!\n");
    }

    freeMemory(playlist, history);

    return 0;
}

