#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ContactNode.h"

/**
 * Main entry point for the Contact List application.
 *
 * prompt user to enter details for three contacts,
 * create linked list of nodes
 *
 * @return 0 if successful.
 */
int main()
{
   char name[CONTACT_FIELD_SIZE];
   char phone[CONTACT_FIELD_SIZE];
   ContactNode *head = NULL;
   ContactNode *tail = NULL;
   ContactNode *newNode = NULL;

   for (int i = 1; i <= 3; i++)
   {
      printf("Person %d\n", i);
      printf("Enter name:\n");
      name[strcspn(name, "\n")] = '\0';

      printf("Enter phone number:\n");
      phone[strcspn(phone, "\n")] = '\0';

      printf("You entered: %s, %s\n\n", name, phone);

      newNode = CreateContactNode(name, phone);
      if (newNode == NULL)
      {
         fprintf(stderr, "Memory allocation failed! Exiting...\n");
         exit(1);
      }

      if (head == NULL)
      {
         head = newNode;
         tail = newNode;
      }
      else
      {
         InsertContactAfter(tail, newNode);
         tail = newNode;
      }
   }

   printf("CONTACT LIST\n");
   ContactNode *current = head;
   while (current != NULL)
   {
      PrintContactNode(current);
      current = GetNextContact(current);
   }

   current = head;
   ContactNode *temp;
   while (current != NULL)
   {
      temp = current;
      current = GetNextContact(current);
      DestroyContactNode(temp);
   }

   return 0;
}
