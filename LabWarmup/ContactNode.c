#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ContactNode.h"

/**
 * Create new contact node
 *
 * @param name name for contact.
 * @param phoneNumInit number for contact
 * @return A pointer to the new node or null
 */
ContactNode *CreateContactNode(char name[], char phoneNumInit[])
{
   ContactNode *newNode = (ContactNode *)malloc(sizeof(ContactNode));
   if (newNode == NULL)
   {
      return NULL;
   }
   strncpy(newNode->contactName, name, CONTACT_FIELD_SIZE - 1);
   newNode->contactName[CONTACT_FIELD_SIZE - 1] = '\0';
   strncpy(newNode->contactPhoneNum, phoneNumInit, CONTACT_FIELD_SIZE - 1);
   newNode->contactPhoneNum[CONTACT_FIELD_SIZE - 1] = '\0';
   newNode->nextNodePtr = NULL;
   return newNode;
}

/**
 * insert new node after the node
 *
 * @param nodeInList pointer to the new node will be inserted.
 * @param newNode node to insert
 * @return 0 on success, else -1
 */
int InsertContactAfter(ContactNode *nodeInList, ContactNode *newNode)
{
   if (nodeInList == NULL || newNode == NULL)
   {
      return -1;
   }
   newNode->nextNodePtr = nodeInList->nextNodePtr;
   nodeInList->nextNodePtr = newNode;
   return 0;
}

/**
 * Get the next node
 *
 * @param nodeInList The current contact node.
 * @return pointer to next node
 */
ContactNode *GetNextContact(ContactNode *nodeInList)
{
   if (nodeInList == NULL)
   {
      return NULL;
   }
   return nodeInList->nextNodePtr;
}

/**
 * Print the details of the node
 *
 * @param thisNode The node to print.
 */
void PrintContactNode(ContactNode *thisNode)
{
   if (thisNode == NULL)
   {
      return;
   }
   printf("Name: %s\n", thisNode->contactName);
   printf("Phone number: %s\n\n", thisNode->contactPhoneNum);
}

/**
 * Frees the memory
 *
 * @param thisNode node that will be destroyed
 */
void DestroyContactNode(ContactNode *thisNode)
{
   if (thisNode != NULL)
   {
      free(thisNode);
   }
}
