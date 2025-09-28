#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>
#include "Garrage.h"

Car *cars=NULL;
int carcount=0;

void loadfromfile()
{
    FILE *fp=fopen(FILE_NAME,"r");
    if(!fp)
    {
        printf("File error\n");
        return ;
    }
    char line[256];
    fgets(line,sizeof(line),fp);  //first line
    fgets(line,sizeof(line),fp);  //headers

    while(!feof(fp))
    {
        cars=realloc(cars,(carcount+1)*sizeof(Car));
        Car *c=&cars[carcount];
        int ret=fscanf(fp,"%d,%[^,],%[^,],%d,%d,%d,%[^,],%[^,],%[^,],%d,%d\n",
                               &c->id,c->brand,c->model,&c->year,&c->price,
                               &c->mileage,c->fuel,c->transmission,c->color,
                               &c->seats,&c->engineCC);

        if(ret!=11)
           break;
        carcount++;
    }
    fclose(fp);
}

int check_login(const char *username,const char *password)
{
    FILE *fp=fopen(LOGIN_FILE,"r");   //this file contains usernames and passwords
    if(fp==NULL)
    {
        printf("FILE OPENING FAILED\n");
        return 0;
    }
    char header[100];
    fgets(header,sizeof(header),fp);
    int id;
    char u[20],p[20];
    while(fscanf(fp, "%d,%19[^,],%19[^\n]", &id,u,p)==3)   //reads from file into the strings
                                                         //SKIPPIG ID IN FSCANF
    {
        u[strcspn(u, "\r\n")] = 0;
        p[strcspn(p, "\r\n")] = 0;

        if((strcmp(username,u)==0 && strcmp(password,p)==0))
        {
            printf("LOGIN SUCCESSFUL\n");
            fclose(fp);
            return 1;
        }
    }
    printf("Invalid username/password\n");
    fclose(fp);
    return 0;
}

int validate_username(const char *username)
{
    FILE *fp=fopen(LOGIN_FILE,"r");
    if(!fp)
    {
        printf("Error in opening\n");
        exit(1);
    }
    rewind(fp);
    char header[100];
    fgets(header,sizeof(header),fp);
    int id;
    char u[20],p[20];
    while(fscanf(fp, "%d,%19[^,],%19[^\n]", &id,u,p)==3)   //reads from file into the strings
    {
        if(strcmp(username,u)==0)
        {
            printf("USERNAME IS ALREADY TAKEN BRUH\n");
            return 0;
        }
    }
    return 1;
}
int validate_password(const char *password)
{
    int len=strlen(password);
    if(len!=4)
    {
        printf("ENTER ONLY 4 DIGITS\n");
        return 0;
    }
    for(int i=0;i<4;i++)
    {
        if(!isdigit(password[i]))
        {
            printf("ENTER ONLY DIGITS\n");
            return 0;
        }
    }
    FILE *fp=fopen(LOGIN_FILE,"r");
    if(!fp)
    {
        printf("Error in opening\n");
        exit(1);
    }
     FILE *fp=fopen(LOGIN_FILE,"r");
    if(!fp)
    {
        printf("Error in opening\n");
        exit(1);
    }
    rewind(fp);
    char header[100];
    fgets(header,sizeof(header),fp);
    int id;
    char u[20],p[20];
    while(fscanf(fp, "%d,%19[^,],%19[^\n]", &id,u,p)==3)   //reads from file into the strings
    {
        if(strcmp(password,p)==0)
        {
            printf("PLEASE ENTER A SECURE PASSWORD\n");
            return 0;
        }
    }
    return 1;
}       
//--------------------------CREATING ACCOUT AND STORING DATA IN HARDDISK------------------------------------
void register_user(const char *username,const char *password)
{
    FILE *fp=fopen(LOGIN_FILE,"a+");
    if(fp==NULL)
    {
        printf("Error opening file\n");
        exit(1);
    }
    rewind(fp);
    char line[256];
    fgets(line,sizeof(line),fp);
    int id=0;
    int tempid;
    char temp_user[20],temp_pass[20];
    while(fgets(line,sizeof(line),fp))
    {
        line[strcspn(line,"\r\n")]=0;
        if(sscanf(line, "%d,%19[^,],%19[^\n]",&tempid, temp_user, temp_pass)==3)
        {
            id=tempid;
        }
    }
    
    fseek(fp,0,SEEK_END);
    if(ftell(fp)>0)
    {
        fseek(fp,-1,SEEK_END);
        int lastchar=fgetc(fp);
        if(lastchar!='\n' && lastchar != EOF)
           fprintf(fp,"\n");
    }
    fprintf(fp, "%d,%s,%s\n",id+1,username,password);
    fclose(fp);
    printf("Data saved successfully\n");
}

//-----------------------MAIN USER VALIDATION-------------------------------------------
int login()
{
    char ch;
    int attempt=0;
    printf("Do u have an account[Y/n]\n");
    scanf(" %c",&ch);
    
    if(ch=='Y' || ch=='y')
    {
       while(attempt<3)
       { 
            char username[20];
            char password[20];
       
            printf("Enter username\n"); 
            scanf("%19s",username);
            printf("Enter password\n");
            scanf("%19s",password);
            if(check_login(username,password))
            {
                return 1;
            }
            else
            {
               attempt++;
            }
        }
        printf("NO MORE ACCESS\n");
        exit(1);
    }   
    else if(ch=='n' || ch=='N')
    {
        char subch;
        printf("ENTER 'Y' IF U JUST WANT TO SEE THE PREFACE OF OUR GARRAGE (or) ENTER 'N' TO CREATE ACCOUNT\n");
        scanf(" %c",&subch);
        if(subch=='Y' || subch=='y')
        {
            printf("----------------------------GARRAGE MENU---------------------------\n");
            printf("0.EXIT\n1.ADD CAR\n2.DISPLAY\n3.UPDATE\n4.DELETE\n5.SEARCH\n6.SORT\n7.REPORT\n");
            exit(1);
        }
        else if(subch=='N' || subch=='n')
        {
            int user=0,pass=0;
            char username[20];
            char password[20];
            while(1)
            {
                printf("Enter the username\n");
                scanf("%s",username);
                user=validate_username(username);  //checking if user already exist
                if(!user)
                   continue;
                else
                   break;
            }
            while(1)
            {
                printf("Enter the password\n");
                scanf("%s",password);
                pass=validate_password(password);  //check password format
                if(!pass)
                  continue;
                else
                   break;
            }
            if(user==1 && pass==1)
            {
                register_user(username,password);
                return 1;
            }
        }         
        
    } 
    else
    {  
       printf("Invalid choice\n");
       return 0;
    }
}
void savetofile() {
    FILE *fp = fopen(FILE_NAME, "w");
    fprintf(fp, "%d\n", carcount);
    fprintf(fp, "ID,Brand,Model,Year,Price,Mileage,Fuel,Transmission,Color,Seats,EngineCC\n");

    for(int i = 0; i < carcount; i++) {
        fprintf(fp, "%d,%s,%s,%d,%d,%d,%s,%s,%s,%d,%d\n",
                cars[i].id, cars[i].brand, cars[i].model,
                cars[i].year, cars[i].price, cars[i].mileage,
                cars[i].fuel, cars[i].transmission, cars[i].color,
                cars[i].seats, cars[i].engineCC);
    }
    fclose(fp);
}

//---------------------CRUD FUNCTIONS---------------------

void addcar()
{
    cars=realloc(cars,(carcount+1)*sizeof(Car));
    Car *newcar=&cars[carcount];
    newcar->id=carcount+1;

    printf("Enter Brand: "); scanf("%s", newcar->brand);
    printf("Enter Model: "); scanf("%s", newcar->model);
    printf("Enter Year: ");scanf("%d", &newcar->year);
    printf("Enter Price: "); scanf("%d", &newcar->price);
    printf("Enter Mileage: "); scanf("%d", &newcar->mileage);
    printf("Enter Fuel Type: "); scanf("%s", newcar->fuel);
    printf("Enter Transmission: "); scanf("%s", newcar->transmission);
    printf("Enter Color: "); scanf("%s", newcar->color);
    printf("Enter Seats: "); scanf("%d", &newcar->seats);
    printf("Enter Engine CC: "); scanf("%d", &newcar->engineCC);

    carcount++;
    savetofile();
    printf("CAR ADDED SUCCESSFULLY\n");

}

void displaycars() 
{
    if(carcount == 0) 
    {
        printf("No cars available!\n");
        return;
    }
    printf("\n%-3s %-10s %-10s %-5s %-10s %-8s %-10s %-12s %-8s %-5s %-8s\n",
           "ID","Brand","Model","Year","Price","Mileage","Fuel","Transmission","Color","Seats","EngineCC");
    for(int i = 0; i < carcount; i++) {
        printf("%-3d %-10s %-10s %-5d %-10d %-8d %-10s %-12s %-8s %-5d %-8d\n",
               cars[i].id, cars[i].brand, cars[i].model, cars[i].year,
               cars[i].price, cars[i].mileage, cars[i].fuel, cars[i].transmission,
               cars[i].color, cars[i].seats, cars[i].engineCC);
    }
}

void updatecar() {
    int id, choice;
    printf("Enter Car ID to update: ");
    scanf("%d", &id);

    if(id < 1 || id > carcount) {
        printf("Invalid Car ID!\n");
        return;
    }

    Car *c = &cars[id - 1];
    printf("1. Price\n2. Mileage\n3. Color\n4. Transmission\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1: printf("New price: "); 
                scanf("%d", &c->price); 
                break;
        case 2: printf("New mileage: "); 
                scanf("%d", &c->mileage); 
                break;
        case 3: printf("New color: "); 
                scanf("%s", c->color); 
                break;
        case 4: printf("New transmission: "); 
                scanf("%s", c->transmission); 
                break;
    }
    savetofile();
    printf("Car updated successfully!\n");
}

void deletecar()
{
    int id;
    printf("Enter the id\n");
    scanf("%d",&id);
    if(id < 1 || id > carcount) 
    {
        printf("Invalid Car ID!\n");
        return;
    }
    for(int i = id - 1; i < carcount - 1; i++) {
        cars[i] = cars[i + 1];
        cars[i].id = i + 1; // Re-assign IDs
    }
    carcount--;
    cars = realloc(cars, carcount * sizeof(Car));
    savetofile();
    printf("Car deleted!\n");
}
void searchMenu() {
    int choice;
    printf("1. Search by Brand\n2. Search by Fuel Type\n3. Search by Price Range\n");
    scanf("%d", &choice);

    if(choice == 1) 
    {
        char brand[30];
        printf("Enter brand: "); 
        scanf("%s", brand);
        for(int i = 0; i < carcount; i++) 
        {
            if(strcasecmp(cars[i].brand, brand) == 0)
                printf("%s %s (%d)\n", cars[i].brand, cars[i].model, cars[i].year);
        }
    }
    else if(choice == 2) {
        char fuel[15];
        printf("Enter fuel: "); 
        scanf("%s", fuel);
        for(int i = 0; i < carcount; i++) 
        {
            if(strcasecmp(cars[i].fuel, fuel) == 0)
                printf("%s %s (%s)\n", cars[i].brand, cars[i].model, cars[i].fuel);
        }
    }
    else if(choice == 3) 
    {
        int min, max;
        printf("Enter min and max price: ");
        scanf("%d %d", &min, &max);
        for(int i = 0; i < carcount; i++) 
        {
            if(cars[i].price >= min && cars[i].price <= max)
                printf("%s %s (₹%d)\n", cars[i].brand, cars[i].model, cars[i].price);
        }
    }
}

void sortMenu()
{
    int choice;
    printf("Sort by: 1.Price 2.Mileage 3.Year\n");
    scanf("%d",&choice);
    for(int i=0;i<carcount-1;i++)
    {
        for(int j=i+1;j<carcount;j++)
        {
            int condition=0;
            if(choice==1)
               condition=cars[i].price > cars[j].price;
            else if(choice==2)
               condition=cars[i].mileage > cars[j].mileage;
            else if(choice==3)
               condition=cars[i].year<cars[j].year;
            if(condition) 
            {
                Car temp = cars[i];
                cars[i] = cars[j];
                cars[j] = temp;
            }
       }
    }
}
    
void reportsMenu()
{
    int totalmileage=0,maxmileage=cars[0].mileage,minmileage=cars[0].mileage;
    int maxindex=0,minindex=0;
    for(int i=0;i<carcount;i++)
    {
        totalmileage += cars[i].mileage;
        if(cars[i].mileage > maxmileage)
        {
            maxmileage=cars[i].mileage;
            maxindex=i;
        }
        if(cars[i].mileage < minmileage)
        {
            minmileage = cars[i].mileage;
            minindex=i;
        }
    }
    printf("Average mileage: %.2f\n",(float)totalmileage/carcount);
    printf("Highest mileage car: %s  %s  (%d)\n",cars[maxindex].brand,cars[maxindex].model,cars[maxindex].mileage);
    printf("Lowest mileage car: %s  %s  (%d)\n",cars[minindex].brand,cars[maxindex].model,cars[maxindex].mileage);

}