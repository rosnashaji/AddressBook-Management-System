#include <stdio.h>  //predefined prototypes included
#include<string.h>  //string manipulation library
#include "contact.h"  //user defined datatypes
#include<ctype.h>  //character type library

//Function definitions

//Function to validate name
int validate_name(char *tmpn)
{
    for(int i=0;tmpn[i];i++)
    {
        if(!isalpha(tmpn[i]) && tmpn[i]!=' ')   // Check if name contains only alphabets and spaces
        {
            printf("Name should contain only alphabets and spaces! Try again.\n");
            return 0;  // Return 0 if name is invalid
        }
    }
    return 1; // Return 1 if name is valid
}
//Function to validate mobile number
int validate_mobile(char *tmpm,AddressBook *addressbook)
{
    for(int i=0;tmpm[i];i++)
    {
        if(!isdigit(tmpm[i])) // Check if mobile number contains only digits
        {
            printf("Mobile number should contain only numbers! Try again.\n");
            return 0;   //Return 0 if mobile number is invalid
        }
    }
    if(strlen(tmpm)!=10) // Check if mobile number has 10 digits
    {
        printf("Mobile number should only have 10 digits! Try again.\n");
        return 0;
    }
    
    if(tmpm[0]<'6')  // Check if first digit of mobile number is between 6 and 9

    {
        printf("First number of Mobile number should be in range of 6 to 9! Try again.\n");
        return 0;
    }
    for(int i=0;i<addressbook->contact_count;i++) // Check if mobile number already exists

    {
        if(strcmp(addressbook->contact_details[i].Mobile_number,tmpm)==0) //comparing
        {
            printf("Entered Mobile number already exists!\nMobile number must be unique.\nTry another number.\n");
            return 0;
        }
    }
    return 1; // Return 1 if mobile number is valid
}

//Function to validate mail id
int validate_mail(char *tmpe,AddressBook *addressbook)
{
    for(int i=0;tmpe[i];i++)
    {
        if(isupper(tmpe[i])) // Check if mail id contains lowercase letters
        {
            printf("Mail id should contain lowercase letters! Try again.\n");
            return 0;
        }    
    }
    if(isdigit(tmpe[0])||!isalpha(tmpe[0])) // Check if mail id starts with alphabet
    {
        printf("Mail id should start with alphabet! Try again.\n");
        return 0;
    }
    char *at_pos=strchr(tmpe,'@'); // Check if mail id contains '@' symbol
    if(at_pos==NULL)
    {
        printf("Mail id should contain '@' symbol!\n");
        return 0;
    }
    if(strstr(tmpe,"@@")!=NULL) // Check if mail id contains only one '@' symbol
    {
        printf("Only one @ symbol should be in the Mail Id! Try again.\n");
        return 0;
    }
    char *dotcom_pos=strchr(at_pos,'.'); // Check if mail id contains '.' symbol after '@'
    if(dotcom_pos==NULL)
    {
        printf("Either '.com' or '.in' must be present at the last of the  Mail Id only once! Try again.\n");
        return 0;
    }
    
    if(strstr(tmpe,"@.")!=NULL) // Check if mail id contains domain name after '@'
    {
        printf("Domain name should be present after @ symbol! Try again.\n");
        return 0;
    }
    
    for(char *p=at_pos+1;p<dotcom_pos;p++)
    {
        if(!isalpha(*p)) // Check if domain name contains only alphabets
        {
            printf("Domain name should not have numbers! Try again.\n");
            return 0;
        }
    }
    for(int i=0;i<addressbook->contact_count;i++) // Check if mail id already exists
    {
        if(strcmp(addressbook->contact_details[i].Mail_ID,tmpe)==0) //comparing
        {
            printf("Entered Mail Id already exists!\nMail Id must be unique.\nTry another Mail Id.\n");
            return 0;
        }
    }
    return 1; // Return 1 if mail id is valid
}

// Function to create a new contact
int create_contact(AddressBook *addressbook)
{ 
    if(addressbook->contact_count>100) // Check if address book is full
    {
        printf("Error:Address book is full\n");
        return 0;
    }
    char tmpn[35];
    name_input:
    printf("Enter a name: ");
    scanf(" %[^\n]",tmpn);
    if(!validate_name(tmpn)) // Validate name
        goto name_input;
    
    strcpy(addressbook->contact_details[addressbook->contact_count].Name,tmpn);  //Copying valid name to addressbook
    
    char tmpm[11];
    mobile_input:
    printf("Enter mobile number: ");
    scanf(" %s",tmpm);
    if(!validate_mobile(tmpm,addressbook)) // Validate mobile number
        goto mobile_input;

    strcpy(addressbook->contact_details[addressbook->contact_count].Mobile_number,tmpm);  //Copying valid mobile number to addressbook

    char tmpe[50];
    mail_input:
    printf("Enter Mail Id: ");
    scanf(" %s",tmpe);
    if(!validate_mail(tmpe,addressbook)) //Validate mail id
        goto mail_input;

    strcpy(addressbook->contact_details[addressbook->contact_count].Mail_ID,tmpe);  //Copying valid mail id to addressbook

    addressbook->contact_count++;
    printf("Contact Added Successfully!\n");
    char choice;
    printf("\nDo you want to continue? (y/n) :");
    scanf(" %c",&choice);
    if(choice=='y'|| choice=='Y')
        return create_contact(addressbook);  // Continue creating contacts
    else if(choice=='n' || choice=='N')
        return 0;  //Exit
    else
        printf("Invalid Option!\n");
        return create_contact(addressbook);  // Invalid option, try again
    return 0;
}

// Function to list all contacts
void list_contacts(AddressBook *addressbook)
{
    if(addressbook->contact_count==0)         // Check if contact list is empty
    {
        printf("Error: Contact list is empty\n");
    }
    int i;
    for(i=0;i<addressbook->contact_count;i++)  //print all contacts to the screen
    {
        printf("\ncontact %d\t%s\t%s\t%s\n",i+1,addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);
    }

}

// Function to search for a contact
int search_contacts(AddressBook *addressbook) 
{
    int option, i, found = 0, count = 0;
    char str[35];
    int arr[20]; // array to store indices of contacts having same name
    while(1)  // infinite loop
    {
        printf("\nSearch Contact menu : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); /* Providing menu */
        scanf("%d", &option);

        if (option == 4) 
            return 0; // Exit

        printf("\nEnter search element: ");
        scanf(" %[^\n]", str);
        count=0,found=0;
        for (i = 0; i < addressbook->contact_count; i++) 
        {
            if((option == 1 && strcasecmp(addressbook->contact_details[i].Name, str) == 0) ||(option == 2 && strcasecmp(addressbook->contact_details[i].Mobile_number, str) == 0) ||(option == 3 && strcasecmp(addressbook->contact_details[i].Mail_ID, str) == 0)) 
            {
                arr[count++] = i; // store index in arr
                found = 1;
            }
        }

        if (!found) 
        {
            printf("\nContact not found! Try Again.\n");
        }
        else
        {
            if (count > 1) //multiple contacts found with same name
            {
                printf("\nMultiple contacts found\n");
                for (i = 0; i < count; i++) 
                {
                    printf("%d. %s\t%s\t%s\n", i + 1, addressbook->contact_details[arr[i]].Name,addressbook->contact_details[arr[i]].Mobile_number,addressbook->contact_details[arr[i]].Mail_ID);
                    
                }
                int select;
                printf("\nSelect the contact: ");  //selecting 1 contact from the contacts having same name
                scanf("%d", &select);
                int index = arr[select - 1]; // get selected contact index
                printf("\nSelected contact: %s\t%s\t%s\n", addressbook->contact_details[index].Name,addressbook->contact_details[index].Mobile_number,addressbook->contact_details[index].Mail_ID);
            
            } 
            else  //contact found with unique name
            {
                int index = arr[0];
                printf("\n1.%s\t%s\t%s\n", addressbook->contact_details[index].Name,addressbook->contact_details[index].Mobile_number,addressbook->contact_details[index].Mail_ID);
            
            }
        }
    }
    return 0; //exit
}

// Function to edit a contact
int edit_contact(AddressBook *addressbook)
{
    int option, i, found = 0, count = 0;
    char str[35];
    int arr[20]; // array to store indices of contacts having same name
    while(1)  //infinite loop
    {
        search_menu:
        printf("\nSearch Contact to edit : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); // Providing menu
        scanf("%d", &option);

        if (option == 4) 
            return 0; // Exit

        printf("\nEnter search element: ");
        scanf(" %[^\n]", str);
        count=0,found=0;
        for (i = 0; i < addressbook->contact_count; i++) 
        {
            if ((option == 1 && strcasecmp(addressbook->contact_details[i].Name, str) == 0)||(option == 2 && strcasecmp(addressbook->contact_details[i].Mobile_number, str) == 0) ||(option == 3 && strcasecmp(addressbook->contact_details[i].Mail_ID, str) == 0)) 
            {
                arr[count++] = i; // store index in arr
                found = 1;
            }
        }

        if (!found) 
        {
            printf("\nContact not found! Try Again.\n");
            goto search_menu;
        }

        int index;
        if (count > 1)  //multiple contacts found with same name
        {
            printf("\nMultiple contacts found\n");
            for (i = 0; i < count; i++) 
            {
                printf("%d. %s\t%s\t%s\n",i + 1,addressbook->contact_details[arr[i]].Name,addressbook->contact_details[arr[i]].Mobile_number,addressbook->contact_details[arr[i]].Mail_ID);
            }
            int select;
            printf("\nSelect the contact: ");  //selecting 1 contact from the contacts having same name
            scanf("%d", &select);
            index = arr[select - 1]; // get selected contact index
        } 
        else  //contact found with unique name
        {
            index = arr[0];
        }    
        printf("\nWhich field do you want to edit?\n");
        int edit_option;
        printf("\nEdit contact menu :\n1.Name\n2.Mobile number\n3.Mail ID\n4.All details\nEnter the option: ");
        scanf("%d", &edit_option);
        printf("\n1. %s\t%s\t%s\n", addressbook->contact_details[index].Name,addressbook->contact_details[index].Mobile_number,addressbook->contact_details[index].Mail_ID);
        char ch;
        switch (edit_option) 
        {
            case 1: //editing name
                    printf("\nEdit this contact's Name? (y/n): ");
                    scanf(" %c",&ch);
                    if(ch=='y' || ch=='Y')
                    {
                        char tmpn[35];
                        name_input:
                        printf("Enter new name: ");
                        scanf(" %[^\n]", tmpn);
                        if (!validate_name(tmpn))  // Validate name
                            goto name_input;
                        strcpy(addressbook->contact_details[index].Name, tmpn);
                        printf("\nContact's Name has been changed successfully!\n");
                    }    
                    break;
            case 2: //editing mobile number
                    printf("\nEdit this contact's Mobile number? (y/n): ");
                    scanf(" %c",&ch);
                    if(ch=='y' || ch=='Y')
                    {
                        char tmpm[11];
                        mobile_input:
                        printf("Enter new mobile number: ");
                        scanf(" %s", tmpm);
                        if (!validate_mobile(tmpm, addressbook))  // Validate mobile number
                            goto mobile_input;
                        strcpy(addressbook->contact_details[index].Mobile_number, tmpm);
                        printf("\nContact's Mobile number has been changed successfully!\n");
                    }  
                    break;
            case 3: //editing mail id
                    printf("\nEdit this contact's Mail Id? (y/n): ");
                    scanf(" %c",&ch);
                    if(ch=='y' || ch=='Y')
                    {
                        char tmpe[35];
                        mail_input:
                        printf("Enter new Mail Id: ");
                        scanf(" %s", tmpe);
                        if (!validate_mail(tmpe, addressbook))  // Validate mail id
                            goto mail_input;
                        strcpy(addressbook->contact_details[index].Mail_ID, tmpe);
                        printf("\nContact's Mail Id has been changed successfully!\n");
                    }   
                    break;
            case 4: //editing all details of the particular contact
                    printf("\nEdit all the details of this contact? (y/n): ");
                    scanf(" %c",&ch);
                    if(ch=='y' || ch=='Y')
                    {
                        char tmpn[35];
                        name1_input:
                        printf("Enter new name: ");
                        scanf(" %[^\n]", tmpn);
                        if (!validate_name(tmpn)) 
                            goto name1_input;
                        strcpy(addressbook->contact_details[index].Name, tmpn); 

                        char tmpm[11];
                        mobile1_input:
                        printf("Enter new mobile number: ");
                        scanf(" %s", tmpm);
                        if (!validate_mobile(tmpm, addressbook)) 
                            goto mobile1_input;
                        strcpy(addressbook->contact_details[index].Mobile_number, tmpm);   
                        
                        char tmpe[35];
                        mail1_input:
                        printf("Enter new Mail Id: ");
                        scanf(" %s", tmpe);
                        if (!validate_mail(tmpe, addressbook)) 
                            goto mail1_input;
                        strcpy(addressbook->contact_details[index].Mail_ID, tmpe);
                        printf("\nContact's all details has been changed successfully!\n");
                    }   
                    break;
            default:
                    printf("Error:Invalid option\n");
                    return 0;
        }
    }
    return 0;  //exit
}

// Function to delete a contact
int delete_contact(AddressBook *addressbook)
{
    int option, i, found = 0, count = 0;
    char str[35];
    int arr[20]; // array to store indices of contacts having same name
    while(1)
    {
        search_menu_del:
        printf("\nDelete Contact by : \n1.Name \n2.Mobile number\n3.Mail ID\n4.Exit\nEnter the option : "); // Providing menu
        scanf("%d", &option);

        if (option == 4) 
            return 0; // Exit

        printf("\nEnter search element: ");
        scanf(" %[^\n]", str);
        count=0,found=0;
        for (i = 0; i < addressbook->contact_count; i++) 
        {
            if ((option == 1 && strcasecmp(addressbook->contact_details[i].Name, str) == 0) ||(option == 2 && strcasecmp(addressbook->contact_details[i].Mobile_number, str) == 0) ||(option == 3 && strcasecmp(addressbook->contact_details[i].Mail_ID, str) == 0)) 
            {
                arr[count++] = i; // store index in arr
                found = 1;
            }
        }

        if (!found) 
        {
            printf("\nContact not found! Try Again.\n");
            goto search_menu_del;
        }

        int index;
        if (count > 1)  //multiple contacts found with same name
        {
            printf("\nMultiple contacts found\n");
            for (i = 0; i < count; i++) 
            {
                printf("%d. %s\t%s\t%s\n", i + 1, addressbook->contact_details[arr[i]].Name,addressbook->contact_details[arr[i]].Mobile_number,addressbook->contact_details[arr[i]].Mail_ID);
            }
            int select;
            printf("\nSelect the contact: "); //selecting 1 contact from the contacts having same name
            scanf("%d", &select);
            index = arr[select - 1]; // get selected contact index
        } 
        else  //contact found with unique name
        {
            index = arr[0];
        }

        printf("\n1. %s\t%s\t%s\n", addressbook->contact_details[index].Name,addressbook->contact_details[index].Mobile_number,addressbook->contact_details[index].Mail_ID);

        char choice;
        printf("\nDelete this contact? (y/n): ");
        scanf(" %c", &choice);
        if (choice == 'y'|| choice =='Y') 
        {
            for (int j = index; j < addressbook->contact_count - 1; j++) 
            {
                addressbook->contact_details[j] = addressbook->contact_details[j + 1];  //contact to be deleted is replaced with next contact
            }
            addressbook->contact_count--; 
            printf("\nContact deleted successfully!\n");
        }
    }

    return 0;  //exit
}

// Function to save contacts to file
int save_contacts(AddressBook *addressbook)
{
    FILE *fptr;
    if((fptr = fopen("data.txt","w"))==NULL)  // Open file in write mode
    {
        fprintf(stderr,"File not found\n");
        return 0;
    }
    fprintf(fptr,"#%d\n",addressbook->contact_count);  // Write contact count to the file 
    for(int i = 0;i<addressbook->contact_count;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);   // Write contact details to file
    }
    fclose(fptr);  // Close file
    return 0;
}

// Function to load contacts from file
int load_contacts(AddressBook *addressbook)
{
    FILE *fptr;
    if((fptr = fopen("data.txt","r"))==NULL)  // Open file in read mode
    {
        fprintf(stderr,"File not found\n");
        return 0;
    }
    fscanf(fptr,"#%d\n",&addressbook->contact_count);  // Read contact count from file

    for(int i=0;i<addressbook->contact_count;i++)
    {
        fscanf(fptr,"%[^,],%[^,],%[^\n]\n",addressbook->contact_details[i].Name,addressbook->contact_details[i].Mobile_number,addressbook->contact_details[i].Mail_ID);  // Read contact details from file
    }
    fclose(fptr);  // close file
    return 1;
}