#ifndef AUTH_H
#define AUTH_H

#include "data.h"

typedef struct {
    Customer* current_customer;
    DataManager* dm;
} Auth;

void init_auth(Auth* auth, DataManager* dm);
int register_customer(Auth* auth, const char* name, const char* email, const char* password);
int login(Auth* auth, const char* email, const char* password);
void logout(Auth* auth);

#endif