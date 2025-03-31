#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "PlaylistNode.h"

/**
 * create new node
 *
 * @param id
 * @param songName song name
 * @param artistName
 * @param songLength
 * @return Pointer to new node
 */
PlaylistNode *CreatePlaylistNode(char id[], char songName[], char artistName[], int songLength)
{
    PlaylistNode *newNode = (PlaylistNode *)malloc(sizeof(PlaylistNode));
    if (newNode == NULL)
        return NULL;

    strncpy(newNode->uniqueID, id, 50);
    strncpy(newNode->songName, songName, 50);
    strncpy(newNode->artistName, artistName, 50);
    newNode->songLength = songLength;
    newNode->nextNodePtr = NULL;

    return newNode;
}

/**
 * insert a new node after node in list
 *
 * @param nodeInList node in list
 * @param newNode The new node to insert
 * @return 0 or -1
 */
int InsertPlaylistNodeAfter(PlaylistNode *nodeInList, PlaylistNode *newNode)
{
    if (nodeInList == NULL || newNode == NULL)
        return -1;

    newNode->nextNodePtr = nodeInList->nextNodePtr;
    nodeInList->nextNodePtr = newNode;
    return 0;
}

/**
 * set next node
 *
 * @param nodeInList current node
 * @param newNode  new node to set next
 * @return 0 or -1
 */
int SetNextPlaylistNode(PlaylistNode *nodeInList, PlaylistNode *newNode)
{
    if (nodeInList == NULL)
        return -1;

    nodeInList->nextNodePtr = newNode;
    return 0;
}

/**
 * get next node from curr node
 *
 * @param nodeInList current node in list
 * @return Pointer to next node
 */
PlaylistNode *GetNextPlaylistNode(PlaylistNode *nodeInList)
{
    if (nodeInList == NULL)
        return NULL;

    return nodeInList->nextNodePtr;
}

/**
 * print details of next node
 *
 * @param thisNode node to print
 */
void PrintPlaylistNode(PlaylistNode *thisNode)
{
    if (thisNode == NULL)
        return;

    printf("Unique ID: %s\n", thisNode->uniqueID);
    printf("Song Name: %s\n", thisNode->songName);
    printf("Artist Name: %s\n", thisNode->artistName);
    printf("Song Length (in seconds): %d\n", thisNode->songLength);
}

/**
 * delete node
 *
 * @param thisNode node to delete
 */
void DestroyPlaylistNode(PlaylistNode *thisNode)
{
    if (thisNode != NULL)
        free(thisNode);
}
