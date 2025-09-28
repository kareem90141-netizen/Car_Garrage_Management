#include<stdio.h>
#include<stdlib.h>
#include "Garrage.h"

int main()
{
    loadfromfile();

    int access=login();  
    printf("\n===== Car Database Management System =====\n");
    int choice;
    while(1)
    {
    printf("1.Add car\n2. Display cars\n3. Update Car\n4. Delete Car\n5. Search Cars\n6. Sort Cars\n7. Reports\n8. Bulk Updates\n0. Exit\n");
    printf("Enter ur choice\n");
    scanf("%d",&choice);
    switch(choice) {
        case 1: if(access) addcar(); 
                else printf("Access Denied!\n"); 
                break;
        case 2: displaycars(); 
                break;
        case 3: if(access) updatecar(); 
                else printf("Access Denied!\n"); 
                break;
        case 4: if(access) deletecar(); 
                else printf("Access Denied!\n"); 
                break;
        case 5: searchMenu(); 
                    break;
        case 6: sortMenu(); 
                    break;
        case 7: reportsMenu(); 
                    break;
        case 0: printf("Exiting...\n"); 
                exit(1);
        default: printf("Invalid choice!\n");
                break;
    }
 }
}