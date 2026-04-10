#include "auth.h"
#include <string.h>

void init_auth(Auth* auth, DataManager* dm) {
    auth->dm = dm;
    auth->current_customer = NULL;
}

int register_customer(Auth* auth, const char* name, const char* email, const char* password) {
    for (int i = 0; i < auth->dm->customer_count; i++) {
        if (strcmp(auth->dm->customers[i].email, email) == 0) {
            return 0;
        }
    }
    if (auth->dm->customer_count >= MAX_CUSTOMERS) return 0;
    Customer* c = &auth->dm->customers[auth->dm->customer_count];
    c->customer_id = auth->dm->customer_count + 1;
    strcpy(c->name, name);
    strcpy(c->email, email);
    strcpy(c->password, password);
    auth->dm->customer_count++;
    return 1;
}

int login(Auth* auth, const char* email, const char* password) {
    for (int i = 0; i < auth->dm->customer_count; i++) {
        if (strcmp(auth->dm->customers[i].email, email) == 0 && strcmp(auth->dm->customers[i].password, password) == 0) {
            auth->current_customer = &auth->dm->customers[i];
            return 1;
        }
    }
    return 0;
}

void logout(Auth* auth) {
    auth->current_customer = NULL;
}
