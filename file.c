/*Name:Annapurna Sannakkii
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


#include <stdio.h>
#include "file.h"

void saveContactsToFile(struct AddressBook *addressBook) 
{
	//open the file write mode
        FILE* fp = fopen("addressBook.csv","w");
	//save contact count as a header
	fprintf(fp, "#%d\n",addressBook->contactCount);
	//write all contact
        for(int i=0;i<addressBook->contactCount;i++)
        {
    
             fprintf(fp,"%s,%s,%s\n",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
	}
	fclose(fp);//close the file
}

void loadContactsFromFile(struct AddressBook *addressBook) 
{
	FILE* fp = fopen("addressBook.csv","r");//open the file read mode
	int i=0;
	while(!(feof(fp)))
        {
		fscanf(fp,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name, addressBook->contacts[i].phone, addressBook->contacts[i].email);
		i++;
	}
	fclose(fp);//close the file
    
}
