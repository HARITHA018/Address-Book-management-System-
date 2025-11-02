#include <stdio.h>                  // Standard input/output
#include <stdlib.h>                 // Standard library for general functions
#include <string.h>                 // For string handling functions
#include<ctype.h>                   // For character handling functions like isdigit(), isupper(), etc.
#include "contact.h"                
#include "file.h"
void listContacts(AddressBook *addressBook) 
{
    printf("\033[0;37m\n%-5s %-20s %-15s %-30s\n\033[0m","NO. ","NAME", "PHONE NUMBER", "Email");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i <addressBook->contactCount&& addressBook->contactCount< 100; i++)     // Loop through contacts and print each one
    {
        printf("\033[0;30m%-5d %-20s %-15s %-30s\033[0m\n", i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone, addressBook->contacts[i].email);
    } 
}
void initialize(AddressBook *addressBook)
{
  Contact contact;
  addressBook->contactCount=0;
  FILE *fp;
  fp=fopen("contact.cvs","r");
  if(fp==NULL)
  {
    printf("Error opening file\n");
    return;
  }
  while (!feof(fp)) 
  {
    if(fscanf(fp, "%[^,],%[^,],%[^\n]\n", contact.name,contact.phone,contact.email) == 3)
    {
        addressBook->contacts[addressBook->contactCount] =contact;
        addressBook->contactCount++;
        if (addressBook->contactCount >= MAX_CONTACTS) 
        break;
    }
  }
  fclose(fp);
}     
int checkphone(AddressBook*addressBook,char*phone)          /*Function definition To check valid phone number or not(10 digits and unique)*/
{
    if(strlen(phone)!=10)
    return 0;
    for(int i=0;phone[i]!='\0';i++)
    {
        if(!isdigit(phone[i]))                  /*isdigit is built-in function to check given string is contain only digits or not*/
        {
            return 0;
        }
    }
    for (int i = 0; i < addressBook->contactCount; i++)           // Check if phone number already exists
    {
        if (!strcmp(addressBook->contacts[i].phone, phone))       /*strcmp is built-in function to compare to strings*/
        {
            return 0;
        }
    }
    return 1;                   // Valid phone number
}
int checkmail(AddressBook*addressBook,char*email)            /*Function definition To validate email (must contain one '@', no uppercase letters, and must be unique)*/
{
    int count=0,j;
    int len=strlen(email);
    for(int i=0;email[i]!='\0';i++)
    {
        if(isupper(email[i]))                   /*isupper case built-in function to check string is contain only lower case or not(No uppercase letters allowed)*/
        return 0;
        if(email[i]=='@')
        {
            for (int j=i+1; j < len - 4; j++)          // Loop through characters before ".com"
            {
                if ((!islower(email[j])))              // Check if character is NOT a lowercase letter
                return 0;                           // Invalid email if any character is not lowercase
            }
        }
    }
    if (len<4||strcmp(email + len - 4, ".com"))
    return 0;
    for (int i = 0; i < addressBook->contactCount; i++)            // Check for duplicate email
    {
        if (!strcmp(addressBook->contacts[i].email, email))         // Check if the last 4 characters are ".com"
        return 0;                                               // Invalid if not ".com"
    }
    return 1;         // Valid email
}
void createContact(AddressBook *addressBook)                /*Function definition To create contact*/
{
    Contact newcontact;
    printf("\033[0;34mENTER CONTACT NAME: \033[0m");
	scanf(" %[^\n]",newcontact.name);
       if(!isalpha(newcontact.name[0]))              //isupper case built-in function, First character must be alphabet
        {
            printf("\033[0;31mENTER A VALID NAME: \033[0m");
            return;
        }
        printf("\033[0;34mENTER PHONE NUMBER: \033[0m");
        scanf("%s",newcontact.phone);
        if(!checkphone(addressBook,newcontact.phone))              /*Function call to check valid phone number or not */
        {
           printf("\033[0;31mENTER A VALID PHONE NUMBER:\033[0m");
           return;
        }
        printf("ENTER MAIL ID: ");
        scanf("%s",newcontact.email);
        if(!checkmail(addressBook,newcontact.email))                 /*Function call to check valid mail or not*/
        {
            printf("\033[0;31mENTER A VALID MAIL: \033[0m");
            return;
        }
        printf("\033[0;34mENTER OPTION:\n1. SAVE CONTACT\n2. CANCEL SAVING CONTACT\n\033[0m");
        int option;
        scanf("%d",&option);                      // Ask user to confirm saving
        {
            switch(option)
            {
                case 1:
                addressBook->contacts[addressBook->contactCount] = newcontact;
                addressBook->contactCount++;
                printf("\033[0;32mCONTACT SAVED SUCCESSFULLY.\033[0m");
                break;
                case 2:
                printf("\033[0;31mCONTACT NOT SAVED.\033[0m");
                break;
                default:
                printf("\033[0;31mENTER A VALID OPTION.\033[0m");  
            }
        }
}
/*---------------------------------SEARCH FUNCTIONS ----------------------------------*/
int searchbyname(AddressBook *addressBook,char*name)              /*Function definition To search contact by name*/
{
    int i, count=0;
    for(i=0;i<addressBook->contactCount;i++)
    {
        if(!strcmp(addressBook->contacts[i].name, name))
        {
            count++;
            printf("%d %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
        }
    }
    return count;
}
int searchbyphone(AddressBook *addressBook,char*phone)                 /*To search contact by phone number*/
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(!strcmp(addressBook->contacts[i].phone, phone))
        {
            printf("\033[0;32mCONTACT IS FOUND.\n\033[0m");
            printf(" %d %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i; 
        }
    }
    printf("\033[0;31mCONTACT IS NOT FOUND.\033[0m");
    return -1;
}
int searchbymail(AddressBook *addressBook,char*email)                 /*To search contact by mail*/
{
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(!strcmp(addressBook->contacts[i].email, email))
        {
            printf("\033[0;32mCONTACT IS FOUND.\n\033[0m");
            printf("%d %s %s %s\n",i+1,addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
            return i;
        }
    }
    printf("\033[0;31mCONTACT IS NOT FOUND.\033[0m");
    return -1;
}
// ...........Unified function to search contact using any field
void searchContact(AddressBook *addressBook)                         /*To search the contact details*/
{
    Contact searchcontact;
    int option;
    printf("\033[0;34mENTER A OPTION TO SEARCH CONTACT:\n1. SEARCH BY NAME\n2. SEARCH BY PHONE NUMBER\n3. SEARCH BY EMAIL\n\033[0m");
    scanf("%d",&option);
    switch(option)
    {
        case 1:
        printf("\033[0;34mENTER CONTACT NAME: \n\033[0m");
        scanf(" %[^\n]",searchcontact.name);
        if(searchbyname(addressBook,searchcontact.name))                          /*Function call To search contact by name */
        printf("\033[0;32mCONTACT IS FOUND.\033[0m");
        else
        printf("\033[0;31mCONTACT IS NOT FOUND.\033[0m");
        break;
        case 2:
        printf("ENTER CONTACT PHONE NUMBER: \n");
        scanf("%s",searchcontact.phone);
        searchbyphone(addressBook,searchcontact.phone);                /*Function call To search contact by phone number*/
        break;
        case 3:
        printf("ENTER CONTACT MAIL: \n");
        scanf("%s",searchcontact.email);
        searchbymail(addressBook,searchcontact.email);                  /*Function call To search contact by mail*/
        break;
        default:
        printf("\033[0;31mINVALID OPTION.\033[0m");
    }
}
/*------------------------------ EDIT  FUNCTIONS -------------------------------------------*/
void editdetails(AddressBook *addressBook,int i) 
{
    Contact newdetails;
    int option;
    printf("ENTER OPTION TO EDIT:\n1.EDIT NAME\n2.EDIT PHONE NUMBER\n3.EDIT MAIL\n");
    scanf("%d",&option);
    switch(option)  
    {
        case 1:
        printf("ENTER A NEW NAME: ");
        scanf(" %[^\n]",newdetails.name);
        if(!isalpha(newdetails.name[0]))                // Ensure name starts with an alphabet
        {
            printf("ENTER A VALID NAME\n");
            return;
        }
        strcpy(addressBook->contacts[i].name,newdetails.name);
        printf("CONTACT UPDATED SUCCESSFULLY");
        break;
        case 2:
        printf("ENTER A NEW PHONENUMBER: ");
        scanf(" %s",newdetails.phone);
        if(!checkphone(addressBook,newdetails.phone))            // this checks format and duplicates
        {
            printf("ENTER A VALID PHONE NUMBER\n");
            return;
        }
        strcpy(addressBook->contacts[i].phone,newdetails.phone);
        printf("CONTACT UPDATED SUCCESSFULLY");
        break;
        case 3:
        printf("ENTER A NEW MAIL: ");
        scanf("%s",newdetails.email);
        if(!checkmail(addressBook,newdetails.email))
        {
          printf("ENTER A VALID MAIL\n");
          return;
        }
       strcpy(addressBook->contacts[i].email,newdetails.email);
       printf("CONTACT UPDATED SUCCESSFULLY");
       break;
       default:
       printf("\033[0;31mINVALID OPTION.\033[0m");
    }
}
// ---------------------- Edit by Phone ------------------------
void editbyphone(AddressBook *addressBook) 
{
    char phone[20];
    printf("ENTER A PHONENUMBER: ");
    scanf("%s",phone);
    int i=searchbyphone(addressBook,phone);
    if(i!=-1)
    {
        editdetails(addressBook,i);
        return;
    }  
}
// ---------------------- Edit by mail ------------------------
void editbymail(AddressBook *addressBook)
{
    char email[50];
    printf("\nENTER A EMAIL: ");
    scanf("%s",email);
    int i=searchbymail(addressBook,email);
    if(i!=-1)
    {
        editdetails(addressBook,i);
        return;
    }
}
// ---------------------- Edit by Name ------------------------
void editbyname(AddressBook *addressBook,char*name) 
{
    int count=searchbyname(addressBook,name);
    if(count==0)
    {
        printf("\033[0;31mCONTACT IS NOT FOUND.\033[0m");
        return;
    }
    else if(count==1)                             // Only one contact found, edit directly
    {  
       for(int i=0;i<addressBook->contactCount;i++)
       {
          if(!strcmp(addressBook->contacts[i].name,name))                 /* strcmp is a built in function to compare two strings*/
          {
            printf("\033[0;32mCONTACT IS FOUND.\033[0m");
            editdetails(addressBook,i);                               /* Function call to update contact details*/
            return;
          }
       }
    }
    else if(count!=1)                      // Multiple contacts found with the same name
    { 
        printf("MULTIPLE CONTACTS DETECTED.");
        printf("\n CHOOSE ANOTHER OPTION:\n1.PHONE NUMBER\n2.EMAIL ID\n");
        int option;
        scanf("%d",&option);
        switch(option)
        {
            case 1:
            editbyphone(addressBook);
            break;
            case 2:
            editbymail(addressBook);
            break;
            default:
            printf("\033[0;31mINVALID OPTION.\033[0m");
        }
    } 
}
// ---------------------- Main Edit Function ------------------------
void editContact(AddressBook *addressBook) 
{
    Contact editcontact;
    int option;
    printf("ENTER AN OPTION TO EDIT CONTACT:\n1.EDIT BY NAME\n2.EDIT BY PHONE NUMBER\n3.EDIT BY EMAIL\n");
    scanf("%d",&option);
    switch(option) {
        case 1:
            printf("\nENTER A NAME: ");
            scanf(" %[^\n]",editcontact.name);
            editbyname(addressBook,editcontact.name);
            break;
        case 2:
            editbyphone(addressBook);
            break;
        case 3:
            editbymail(addressBook);
            break;
        default:
            printf("\033[0;31mINVALID OPTION.\033[0m");
    }
}
/* -------------------------- DELETE FUNCTIONS ---------------------------*/
void confirmation(AddressBook *addressBook,int i)                  /*(To check delete contact or not)Ask for confirmation before deleting*/
{
    printf("\nENTER OPTION:\n1. DELETE CONTACT\n2. CANCEL DELETING CONTACT\n");
    int option;
    scanf("%d",&option);
    {
        switch(option)
        {
            case 1:
            for(int j=i;j<addressBook->contactCount;j++)
            {
                addressBook->contacts[j]=addressBook->contacts[j+1];                // Shift contacts left to remove deleted one
            }
            addressBook->contactCount--;                // Reduce count
            printf("CONTACT DELETED SUCCESSFULLY."); 
            break;
            case 2:
            printf("CONTACT NOT DELETED.");
            break;
            default:
            printf("\033[0;31mINVALID OPTION.\033[0m");
        }
    }
}
// ---------------------- Delete by Phone ------------------------
void deletebyphone(AddressBook *addressBook)                 /*Function definition To delete contact by phone number*/
{
    char phone[20];
    printf("\nENTER A PHONENUMBER: ");
    scanf("%s",phone);
    int i=searchbyphone(addressBook,phone);
    if(i!=-1)
    {
        confirmation(addressBook,i);
        return;
    }  
}
// ---------------------- Delete by mail ------------------------
void deletebymail(AddressBook *addressBook)                     /*Function definition To delete contact by mail*/
{
    char email[50];
    printf("\nENTER AN EMAIL: ");
    scanf("%s",email);
    int i=searchbymail(addressBook,email);
    if(i!=-1)
    {
        confirmation(addressBook,i);
        return;
    }
}
/* ---------------------- Delete by name ------------------------*/
void deletebyname(AddressBook *addressBook,char*name)                   /*Function definition To delete contact by name*/
{
    int count=searchbyname(addressBook,name);
    if(count==0)
    {
        printf("\033[0;31mCONTACT IS NOT FOUND.\033[0m");
        return;
    }
    else if(count==1)
    {
       for(int i=0;i<addressBook->contactCount;i++)
       {
          if(!strcmp(addressBook->contacts[i].name,name))                 /* strcmp is a built in function to compare two strings*/
          {
            printf("\033[0;32mCONTACT IS FOUND.\033[0m");
            confirmation(addressBook,i);                               /* Function call to update contact details*/
            return;
          }
       }
    }
    else if(count!=1)
    {
        printf("MULTIPLE CONTACTS DETECTED.");
        printf("\nCHOOSE ANOTHER OPTION:\n1.PHONE NUMBER\n2.EMAIL ID\n");
        int option;
        scanf("%d",&option);
        switch(option)
        {
            case 1:
            deletebyphone(addressBook);
            break;
            case 2:
            deletebymail(addressBook);
            break;
            default:
            printf("\033[0;31mINVALID OPTION.\033[0m");
        }
    } 
}
// ---------------------- Main Delete Function ------------------------
void deleteContact(AddressBook *addressBook)
{
	Contact deletecontact;
    int option;
    printf("ENTER AN OPTION TO DELETE CONTACT:\n1. DELETE BY NAME \n2. DELETE BY PHONE NUMBER\n3. DELETE BY EMAIL\n");
    scanf("%d",&option);
    switch(option)
    {
        case 1:
        printf("ENTER CONTACT NAME: \n");
        scanf(" %[^\n]",deletecontact.name);
        deletebyname(addressBook,deletecontact.name);                        /*Function call To delete contact by name */
        break;
        case 2:
        deletebyphone(addressBook);                     /*Function call To delete contact by phone number */
        break;
        case 3:
        deletebymail(addressBook);                        /*Function call To delete contact by email */
        break;
        default:
        printf("\033[0;31mINVALID OPTION.\033[0m");
    }
}