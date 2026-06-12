/*
Name : Rosna Shaji
Date : 25-01-2026
Description : Project 1:- ADDRESSBOOK
              Functionalities:
              1.Create Contact:- The create_contact function allows users to add new contacts to the address book by providing name, mobile number, and mail ID. It validates the input data to ensure that the contact information is accurate and unique.
              2.Search Contact:- The search_contacts function enables users to search for contacts by name, mobile number, or mail ID, making it easy to find specific contacts in the address book. It displays the search results and allows users to select the desired contact.
              3.Edit Contact:- The edit_contact function allows users to modify existing contact information, including name, mobile number, and mail ID. It ensures that the updated data is validated before saving the changes.
              4.Delete Contact:- The delete_contact function enables users to remove unwanted contacts from the address book. It prompts for confirmation before deleting the contact to prevent accidental deletion.
              5.List Contact:- The list_contacts function displays all the contacts stored in the address book, showing their name, mobile number, and mail ID. This feature helps users to view and manage their contact list.
              6.Save Contact:- The save_contacts function saves the current contact details in the address book to a file, ensuring that the data is persisted even after the program exits. It writes the contact count and individual contact details to the file.
              7.Load Contact:- The load_contacts function loads the contact data from a file into the address book when the program starts. It reads the contact count and individual contact details from the file and populates the address book.

*/
#include <stdio.h>
#include "contact.h"
/* Structure declaration */

int main()
{
    /* Variable and structure definition */
    int option;
    AddressBook addressbook;
    addressbook.contact_count = 0;
    load_contacts(&addressbook);
    while (1)
    {
        printf("\nAddress book menu\n"); /* Give a prompt message for a user */
        printf("1.Add contact\n2.search contact\n3.Edit contact\n4.Delete contact\n5.Display contact\n6.Save contact\n7.Exit\n");
        printf("Enter the option : ");
        scanf("%d", &option);

        switch (option) /* Based on choosed option */
        {
            case 1:
        
                create_contact(&addressbook);
                break;
        
            case 2:
        
                search_contacts(&addressbook);
                break;

            case 3:
                
                edit_contact(&addressbook);
                break;

            case 4:
                
                delete_contact(&addressbook);
                break;
        
            case 5:

                printf("\nList Contacts:\n");
                list_contacts(&addressbook);
                break;
        
            case 6:
                
                save_contacts(&addressbook);
                printf("\nContacts have been saved successfully!\n");
                break;

            case 7:
                printf("\nINFO : Save and Exit...\n");
                save_contacts(&addressbook);
                return 0;

            default:
                printf("Invalid option \n");
                break;
        }
    }
    return 0;
}
