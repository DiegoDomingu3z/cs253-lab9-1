/**
 * @author: Diego Dominguez
 * @Date: 3-30-25
 *
 * linked list of playlist node
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PlaylistNode.h"

/**
 * menu
 *
 * @param playlistTitle title of playlist
 */
void PrintMenu(char playlistTitle[])
{
    printf("\n%s PLAYLIST MENU\n", playlistTitle);
    printf("a - Add song\n");
    printf("r - Remove song\n");
    printf("c - Change position of song\n");
    printf("s - Output songs by specific artist\n");
    printf("t - Output total time of playlist (in seconds)\n");
    printf("o - Output full playlist\n");
    printf("q - Quit\n\n");
    printf("Choose an option:\n");
}

int main()
{
    char playlistTitle[100];
    PlaylistNode *head = NULL;
    PlaylistNode *tail = NULL;
    char option;

    printf("Enter playlist's title:\n");
    fgets(playlistTitle, sizeof(playlistTitle), stdin);
    size_t len = strlen(playlistTitle);
    if (len > 0 && playlistTitle[len - 1] == '\n')
        playlistTitle[len - 1] = '\0';

    do
    {
        PrintMenu(playlistTitle);
        scanf(" %c", &option);
        getchar();

        if (option == 'a')
        {
            // Add song
            char uniqueID[50], songName[50], artistName[50];
            int songLength;
            printf("\nADD SONG\n");
            printf("Enter song's unique ID:\n");
            fgets(uniqueID, sizeof(uniqueID), stdin);
            uniqueID[strcspn(uniqueID, "\n")] = '\0';

            printf("Enter song's name:\n");
            fgets(songName, sizeof(songName), stdin);
            songName[strcspn(songName, "\n")] = '\0';

            printf("Enter artist's name:\n");
            fgets(artistName, sizeof(artistName), stdin);
            artistName[strcspn(artistName, "\n")] = '\0';

            printf("Enter song's length (in seconds):\n");
            scanf("%d", &songLength);
            getchar(); // clear newline

            PlaylistNode *newNode = CreatePlaylistNode(uniqueID, songName, artistName, songLength);
            if (newNode == NULL)
            {
                printf("Error: Unable to create PlaylistNode\n");
                continue;
            }

            if (head == NULL)
            {
                head = newNode;
                tail = newNode;
            }
            else
            {
                tail->nextNodePtr = newNode;
                tail = newNode;
            }
        }
        else if (option == 'r')
        {
            char removeID[50];
            printf("\nREMOVE SONG\n");
            printf("Enter song's unique ID:\n");
            fgets(removeID, sizeof(removeID), stdin);
            removeID[strcspn(removeID, "\n")] = '\0';

            PlaylistNode *current = head, *prev = NULL;
            int found = 0;
            while (current != NULL)
            {
                if (strcmp(current->uniqueID, removeID) == 0)
                {
                    found = 1;
                    break;
                }
                prev = current;
                current = current->nextNodePtr;
            }

            if (found)
            {
                if (prev == NULL)
                {
                    head = current->nextNodePtr;
                    if (current == tail)
                        tail = head;
                }
                else
                {
                    prev->nextNodePtr = current->nextNodePtr;
                    if (current == tail)
                        tail = prev;
                }
                printf("\"%s\" removed\n", current->songName);
                DestroyPlaylistNode(current);
            }
        }
        else if (option == 'c')
        {
            int currPos, newPos;
            printf("\nCHANGE POSITION OF SONG\n");
            printf("Enter song's current position:\n");
            scanf("%d", &currPos);
            printf("Enter new position for song:\n");
            scanf("%d", &newPos);
            getchar();

            int listLength = 0;
            PlaylistNode *temp = head;
            while (temp != NULL)
            {
                listLength++;
                temp = temp->nextNodePtr;
            }
            if (currPos < 1 || currPos > listLength)
                continue;

            if (newPos < 1)
                newPos = 1;
            if (newPos > listLength)
                newPos = listLength;
            if (currPos == newPos)
                continue;

            PlaylistNode *nodeToMove = head, *prev = NULL;
            int pos = 1;
            while (pos < currPos)
            {
                prev = nodeToMove;
                nodeToMove = nodeToMove->nextNodePtr;
                pos++;
            }

            if (prev == NULL)
            {
                head = nodeToMove->nextNodePtr;
            }
            else
            {
                prev->nextNodePtr = nodeToMove->nextNodePtr;
            }
            if (nodeToMove == tail)
            {
                tail = prev;
            }

            if (newPos == 1)
            {
                nodeToMove->nextNodePtr = head;
                head = nodeToMove;
            }
            else
            {
                PlaylistNode *prev2 = NULL;
                temp = head;
                pos = 1;
                while (pos < newPos)
                {
                    prev2 = temp;
                    temp = temp->nextNodePtr;
                    pos++;
                }
                prev2->nextNodePtr = nodeToMove;
                nodeToMove->nextNodePtr = temp;
                if (nodeToMove->nextNodePtr == NULL)
                    tail = nodeToMove;
            }
            printf("\"%s\" moved to position %d\n", nodeToMove->songName, newPos);
        }
        else if (option == 's')
        {
            char artistSearch[50];
            printf("\nOUTPUT SONGS BY SPECIFIC ARTIST\n");
            printf("Enter artist's name:\n");
            fgets(artistSearch, sizeof(artistSearch), stdin);
            artistSearch[strcspn(artistSearch, "\n")] = '\0';

            PlaylistNode *current = head;
            int pos = 1;
            while (current != NULL)
            {
                if (strcmp(current->artistName, artistSearch) == 0)
                {
                    printf("%d.\n", pos);
                    PrintPlaylistNode(current);
                    printf("\n");
                }
                current = current->nextNodePtr;
                pos++;
            }
        }
        else if (option == 't')
        {
            int totalTime = 0;
            PlaylistNode *current = head;
            while (current != NULL)
            {
                totalTime += current->songLength;
                current = current->nextNodePtr;
            }
            printf("\nOUTPUT TOTAL TIME OF PLAYLIST (IN SECONDS)\n");
            printf("Total time: %d seconds\n", totalTime);
        }
        else if (option == 'o')
        {
            printf("\n%s - OUTPUT FULL PLAYLIST\n", playlistTitle);
            if (head == NULL)
            {
                printf("Playlist is empty\n");
            }
            else
            {
                PlaylistNode *current = head;
                int pos = 1;
                while (current != NULL)
                {
                    printf("%d.\n", pos);
                    PrintPlaylistNode(current);
                    printf("\n");
                    current = current->nextNodePtr;
                    pos++;
                }
            }
        }

    } while (option != 'q');

    while (head != NULL)
    {
        PlaylistNode *temp = head;
        head = head->nextNodePtr;
        DestroyPlaylistNode(temp);
    }

    return 0;
}
