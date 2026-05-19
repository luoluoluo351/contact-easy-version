#define _CRT_SECURE_NO_WARNINGS
//头文件写类型声明

#include <stdio.h>
#include <string.h>
#include <assert.h>
#include <stdlib.h>
#include <errno.h>

#define INIT_CP 3
#define INC_CP 2
typedef struct PeoInfo 
{
	char name[20];
	char gender[10];
	char tele[12];
	int age;
	char addr[30];
}PeoInfo;

typedef struct Contact
{
	PeoInfo* data;
	int count;
	int capacity;
}Contact;

int InitialCon(Contact* pc);

void AddContact(Contact* pc);

void ContactShow(Contact* pc);

void DelContact(Contact* pc);

void SearchContact(Contact* pc);

void ModifyContact(Contact* pc);

void SortContact(Contact* pc);

void DestroyCon(Contact* pc);




