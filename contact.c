/*Name:Annapurna Sannakki                                                                                                                                   Date : 10/10/2025                                                                                                                                           Project:AddressBook                                                                                                                                         Register no : 25021_187                                                                                                                                     Description : The Address Book Management System is a menu-driven C program designed to store, manage, and retrieve personal contact information. It allows users to create, search, edit, delete, and display contact details such as names, phone numbers, email IDs, and addresses.

1.Create Contact : Add new contact details
2.Search Contact : Find a contact by name or phone number
3.Edit Contact : Edit existing contact details
4.Delete Contact – Delete a contact from the database
5.List All Contacts – Display all stored contacts in a readable format
6.Exit – Safely terminate the program*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

void listContacts(struct AddressBook *addressBook) 
{
    /* Define the logic for print the contacts */
	if(addressBook->contactCount == 0)
	{
		printf("AddressBook is empty.\n");
		return;
	}
	printf("-------Contact List--------\n");
	for(int i=0;i<addressBook->contactCount;i++)
	{
		printf("Contact %d:\n",i+1);
		printf("Name: %s\n",addressBook->contacts[i].name);
		printf("Phone: %s\n",addressBook->contacts[i].phone);
		printf("Email: %s\n",addressBook->contacts[i].email);
		printf("----------------------\n");
	}
}

void initialize(struct AddressBook *addressBook) {
    addressBook->contactCount = 0;
  //populateAddressBook(addressBook);

    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}

void saveAndExit(struct AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}
int valid_mob(const char *mob)
{
	int len = strlen(mob);
	if(len != 10)
	    return 0;
	for(int i=0;i<len;i++)
	{
		if(!isdigit(mob[i]))
			return 0;//invalid
	}
         return 1;//valid
}
int unique_phone(struct AddressBook *addressBook, const char *phone)
{
	for(int i=0;i<addressBook->contactCount;i++)
	{
		if(strcmp(addressBook->contacts[i].phone,phone) == 0)
		{
			return 0;//not unique
		}
	}
	return 1;//unique
}
int valid_email(const char *email)
{
	if(strchr(email, '@') == NULL)
		return 0;//invalid
	if(strstr(email, ".com") == NULL)
		return 0;//invalid
	return 1;//valid
}
int unique_email(struct AddressBook *addressBook, const char *email)
{
	for(int i=0;i<addressBook->contactCount;i++)
	{
		if(strcmp(addressBook->contacts[i].email,email) == 0)
		{
			return 0;//not unique
		}
	}
	return 1;//unique
}

void createContact(struct AddressBook *addressBook)
{
    /* Define the logic to create a Contacts */
	int i = addressBook->contactCount;
	int flag = 0;

	printf("Enter name:");
	scanf(" %[^\n]",addressBook->contacts[i].name);
        
	flag = 0;
	while(!flag)
	{

	      printf("Enter phone:");
	      scanf(" %[^\n]",addressBook->contacts[i].phone);
	      getchar();
	      if(!valid_mob(addressBook->contacts[i].phone))
	      {
		      printf("Invalid mobile number\n");//invalid number
	      }
	      else if(!unique_phone(addressBook, addressBook->contacts[i].phone))
	      {
	               printf("Mobile number already exist\n");//not unique
	      }
	      else
	      {
		      flag = 1;
	      }
	}
	flag = 0;
	while(!flag)
	{
	     printf("Enter email:");//enter the email
	     scanf(" %[^\n]",addressBook->contacts[i].email);
	
	     if(!valid_email(addressBook->contacts[i].email)) //validation part
	     {
	       	    printf("Invalid email\n");//invalid
	     }
	     else if(!unique_email(addressBook, addressBook->contacts[i].email)) //unique is there or not
	     {
		    printf("Email already exist\n");//not unique
	     }
	    else
	    {
		    flag = 1;
	    }
	}
	addressBook->contactCount++;
	printf("Contact addedd successfully\n");
}
void searchContact(struct AddressBook *addressBook) 
{
    /* Define the logic for search */
	int option;
	char search[100];
	int flag = 0;

	printf("Which field you want search:\n");
	printf("1.search by name\n");
	printf("2.search by phone\n");
	printf("3.search by email\n");

	printf("Enter the option:");
	scanf("%d",&option);
	getchar();

	if(option == 1)
	{
		printf("Enter name to search:");//name to search
		scanf(" %[^\n]",search);
	        for(int i=0;i<addressBook->contactCount;i++)
	        {
                      if(strcmp(search,addressBook->contacts[i].name) == 0)
	              {
		           printf("Contact found\n");
		           printf("Name : %s\n",addressBook->contacts[i].name);
		           printf("Phone : %s\n",addressBook->contacts[i].phone);
		           printf("Email : %s\n",addressBook->contacts[i].email);
		           flag  = 1;
		           break;
	               }
		}
	}
	else if(option == 2)
	{
		printf("Enter phone to search:");//phone to search
		scanf("%[^\n]",search);
	
	        for(int i =0;i<addressBook->contactCount;i++)
	        {
		       if(strcmp(search,addressBook->contacts[i].phone) == 0)//compare here addressbook count and entered number
		       {
		        	printf("Contact found\n");
			        printf("Name : %s\n",addressBook->contacts[i].name);
			        printf("Phone : %s\n",addressBook->contacts[i].phone);
			        printf("Email : %s\n",addressBook->contacts[i].email);
			        flag = 1;
			        break;
		       }
	       }
	  
	}
	else if(option == 3)
	{
		printf("Enter email to search:");//email to search
		scanf("%[^\n]",search);
	
	        for(int i=0;i<addressBook->contactCount;i++)
	        {
	         	if(strcmp(search,addressBook->contacts[i].email) == 0)
		        {
			      printf("Contact found\n");
			      printf("Name : %s\n",addressBook->contacts[i].name);//displayed name
			      printf("Phone : %s\n",addressBook->contacts[i].phone);//displayed phone
			      printf("Email : %s\n",addressBook->contacts[i].email);//displayed email
			      flag = 1;
			      break;
		        }
	        }
	}
	else
        {	
	     printf("invalid input\n");
	     return;
	}
	if(!flag)
	{
	        printf("Contact not found\n");
	}
}
void editContact(struct AddressBook *addressBook)
{
    /* Define the logic for Editcontact */
    int option;
    char search[100];
    int flag = 0;
    char newValue[100];
    int arr;
    int i;

    printf("Which field you want to edit:\n");//search which field we want to edit
    printf("1.search by name:\n");
    printf("2.search by phone:\n");
    printf("3.search by email:\n");

    printf("Enter the option:");
    scanf("%d",&option);
    getchar();

    if(option == 1)
    {
	    printf("Enter the name to search:");//name to search
	    scanf(" %[^\n]",search);
            
	    int index = -1;
	    for(int i=0;i<addressBook->contactCount;i++)                                                
	    {                                                                                                   
		if(strcmp(search,addressBook->contacts[i].name)==0)                                         
		{                                                                                                   
		    printf("Contact found %d\n",i+1);                                                    
		    printf("Name : %s\n",addressBook->contacts[i].name);//displayed name                                        
		    printf("Phone : %s\n",addressBook->contacts[i].phone);//displayed phone                                      
		    printf("Email : %s\n",addressBook->contacts[i].email);//displayed email                                                                         
		    flag = 1;
		    index = i;
		}
	    }
	    if(!flag)
	    {
		    printf("contact not found\n");
		    return;
	    }
	    else
	    {
               printf("Enter the index(1 to %d):",addressBook->contactCount);//here we search by index
	       scanf("%d",&arr);
	       arr = arr-1;

	        if(arr >= 0 && arr < addressBook->contactCount)
	         {
		       printf("Enter new name:");
                       scanf(" %[^\n]",newValue);
                       strcpy(addressBook->contacts[index].name,newValue);//new name updated
		       printf("Name updated successfully\n");
		 }
		else
		{
			printf("Invalid index\n");
			return;
		}
	    }
    }

    else if(option == 2)
    {
	   printf("Enter phone to search:");//phone to search
	   scanf(" %[^\n]",search);                                                                                                                                     for(int i=0;i<addressBook->contactCount;i++)                                               
	   {                                                                                                  

		   if(strcmp(search,addressBook->contacts[i].phone) == 0)                                      
		   {                                                                                                    
			   printf("Contact found %d\n",arr);                                                                 
			   printf("Name : %s\n",addressBook->contacts[i].name);//displayed name                                        
			   printf("Phone : %s\n",addressBook->contacts[i].phone);//displayed phone                                      
			   printf("Email : %s\n",addressBook->contacts[i].email);//displayed email
                           
			   while(1)
			   {
                              printf("Enter new phone:");//here we enter new number
			      scanf(" %[^\n]",newValue);
			      if(!valid_mob(newValue))//here we check is it valid or not
			       {
			            printf("Invalid input\n");//invalid phone number
			       }
			       else
			       {
			             strcpy(addressBook->contacts[i].phone,newValue);//new number updated
			             printf("Phone updated successfully\n");
				     break;
			        }
			   }
			   flag = 1;
			   {
			     break;
			   }
		   }
	   }
	   if(!flag)
	   {
		   printf("contact not found\n");
	   }
    }                     
    else if(option == 3)
    {
	    printf("Enter email to search:");//here search by email                                                            
	    scanf(" %[^\n]",search);                                                                                                                                     for(int i =0;i<addressBook->contactCount;i++)                                               
	     {                                                                                                  
	  	    if(strcmp(search,addressBook->contacts[i].email) == 0)                                      
		    {                                                                                                    
			    printf("Contact found %d\n",arr);                                                                 
			    printf("Name : %s\n",addressBook->contacts[i].name);//displayed name                                        
			    printf("Phone : %s\n",addressBook->contacts[i].phone);//displayed phone number                                      
			    printf("Email : %s\n",addressBook->contacts[i].email);//displayed email
                            
		            while(1)
			    {
				    printf("Enter new email:");//here we enter new email
                                    scanf(" %[^\n]",newValue);
                        
                                    if(!valid_email(newValue))
                                    {
                                        printf("Invalid input\n");//invalid
                                    }
                                    else
                                    {
				        strcpy(addressBook->contacts[i].email,newValue);//new email updated
                                        printf("Email updated successfully\n");
				        break;
                                     }
			    }
			    flag = 1;
			    {
				 break;
			    }
		   }
	}
	if(!flag)
	{
		 printf("contact not found\n");
	}
    }
}
void deleteContact(struct AddressBook *addressBook)
{
    /* Define the logic for deletecontact */
	int option;
	int index;
	int flag = 0;
	char search[50];
	int i;
	int count=0;
	int arr[100];

	printf("Which field you want to delete\n");//here we choose the whoch field we wnt to delete
	printf("1.search by name:\n");                                                              
	printf("2.search by phone:\n");                                                             
	printf("3.search by email:\n");                                                                                                                                                         
	printf("Enter the option:");                                                                
	scanf("%d",&option);                                                                        
	getchar();
        
	if(option == 1)                                                                             
	{                                                                                                   
		printf("Enter the name to search:");//here we enter name to search                                                        
		scanf(" %[^\n]",search);                                                                     
		for(int i=0;i<addressBook->contactCount;i++)                                                
		{                                                                                                   
			if(strcmp(search,addressBook->contacts[i].name) == 0)                                         
			{
			        arr[count] = i;				      
				printf("contact found %d\n",i+1);
                                printf("Name: %s\n",addressBook->contacts[i].name);//displayed here name
				printf("Phone: %s\n",addressBook->contacts[i].phone);//displayed here phone number
				printf("Email: %s\n",addressBook->contacts[i].email);//displayed here email
				index=i;
				count++;
			}
		}                                                                          
                if(count == 0)
                {
                       printf("contact not found\n");
                }
                else
                {
                        char choicestr[50];//choicestr for counting the number 
                        printf("Enter the contact you want to delete(1-%d):",addressBook->contactCount);
                        scanf("%s",choicestr);

			int choice = atoi(choicestr);//here we convert char to int
                        if(choice >= 1 && choice <= addressBook->contactCount)
                        {
                             int index = arr[choice-1];
                             for(int j=index;j<addressBook->contactCount-1;j++)
                             {
                                      addressBook->contacts[j] = addressBook->contacts[j+1];
			     }			      
                             addressBook->contactCount--;                                                         
                             printf("contact deleted successfully\n");
		       }
			else
			{
				printf("Invalid input\n");
			}
		}
	}

	else if(option == 2)
	{
	printf("Enter the phone to search:");//here search by mobile number
		scanf(" %[^\n]",search);
		for(int i=0;i<addressBook->contactCount;i++)
		{
		      if(strcmp(search,addressBook->contacts[i].phone) == 0)
		      {
			      printf("contact found\n");
			      printf("Name : %s\n",addressBook->contacts[i].name);//name display
			      printf("Phone : %s\n",addressBook->contacts[i].phone);//phone display
			      printf("Email : %s\n",addressBook->contacts[i].email);//email display

			      for(int j=i;j<addressBook->contactCount-1;j++)
			      {
				     addressBook->contacts[j] = addressBook->contacts[j+1];
			      }
			      addressBook->contactCount--;
			      printf("contact deleted successfully\n");
			      flag = 1;
			      break;
		      }
		}
		if(!flag)
		{
		printf("contact not found\n");
		}
	}
	else if(option == 3)
	{
		printf("Enter the email to search:");//here we search by email
                scanf(" %[^\n]",search);
                for(int i=0;i<addressBook->contactCount;i++)
                {
                      if(strcmp(search,addressBook->contacts[i].email) == 0)
                      {
                              printf("contact found\n");//contact found
                              printf("Name : %s\n",addressBook->contacts[i].name);//display name
                              printf("Phone : %s\n",addressBook->contacts[i].phone);//display phone number
                              printf("Email : %s\n",addressBook->contacts[i].email);//display email

                              for(int j=i;j<addressBook->contactCount-1;j++)
                              {
                                     addressBook->contacts[j] = addressBook->contacts[j+1];
                              }
                              addressBook->contactCount--;//count decrement
                              printf("contact deleted successfully\n");
                              flag = 1;
			      break;
                      }
                }
                if(!flag)
                {
                printf("contact not found\n");
                }
        }
}
