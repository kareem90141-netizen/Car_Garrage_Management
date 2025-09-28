#pragma once
#include<stdio.h>


#define LOGIN_FILE "Login_credentials.csv"
#define FILE_NAME "cars.csv"
typedef struct {
    int id;
    char brand[30];
    char model[30];
    int year;
    int price;
    int mileage;
    char fuel[15];
    char transmission[15];
    char color[15];
    int seats;
    int engineCC;
} Car;

extern Car *cars;
extern int carcount;

#define LOGIN_FILE "Login_credentials.csv"
#define FILE_NAME "cars.csv"

void loadfromfile();
void savetofile();
void addcar();
void displaycars();
void updatecar();
void deletecar();
void searchMenu();
void sortMenu();
void reportsMenu();


int login();
int check_login(const char *username,const char *password);
int validate_username(const char *username);
int validate_password(const char *password);
void register_user(const char *username,const char *password);
