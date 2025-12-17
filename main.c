/*Name:Annapurna Sannakki
Date : 10/10/2025
Project:AddressBook
Register no : 25021_187
Description : The Address Book Management System is a menu-driven C program designed to store, manage, and retrieve personal contact information. It allows users to create, search, edit, delete, and display contact details such as names, phone numbers, email IDs, and addresses.

1.Create Contact : Add new contact details
2.Search Contact : Find a contact by name or phone number
3.Edit Contact : Edit existing contact details
4.Delete Contact – Delete a contact from the database
5.List All Contacts – Display all stored contacts in a readable format
6.Exit – Safely terminate the program*/

#include "contact.h"

int main() 
{
    int choice;
    struct AddressBook addressBook;
   initialize(&addressBook); // Initialize the address book
    do 
    {
	printf("\nAddress Book Menu:\n");
	printf("1. Create contact\n");
	printf("2. Search contact\n");
	printf("3. Edit contact\n");
	printf("4. Delete contact\n");
	printf("5. List all contacts\n");
	printf("6. Exit\n");
	printf("Enter your choice: ");
	scanf("%d", &choice);

	switch (choice) 
	{
	    case 1:
		createContact(&addressBook);
		break;
	    case 2:
		searchContact(&addressBook);
		break;
	    case 3:
		editContact(&addressBook);
		break;
	    case 4:
		deleteContact(&addressBook);
		break;
	    case 5:
		listContacts(&addressBook);
		break;
	    case 6:
		printf("Saving and Exiting...\n");
		saveContactsToFile(&addressBook);
		break;
	    default:
		printf("Invalid choice. Please try again.\n");
	}
    } while (choice != 6);

    return 0;
}
