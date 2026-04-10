#ifndef CUSTOMER_H
#define CUSTOMER_H

typedef struct {
    int customer_id;
    char name[50];
    char email[50];
    char password[50];
} Customer;

#endif