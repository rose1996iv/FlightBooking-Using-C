#ifndef DATA_H
#define DATA_H

#include "flight.h"
#include "customer.h"
#include "booking.h"

#define MAX_FLIGHTS 100
#define MAX_CUSTOMERS 100
#define MAX_BOOKINGS 100

typedef struct {
    Flight flights[MAX_FLIGHTS];
    int flight_count;
    Customer customers[MAX_CUSTOMERS];
    int customer_count;
    Booking bookings[MAX_BOOKINGS];
    int booking_count;
} DataManager;

void load_flights(DataManager* dm);
void save_flights(DataManager* dm);
void load_customers(DataManager* dm);
void save_customers(DataManager* dm);
void load_bookings(DataManager* dm);
void save_bookings(DataManager* dm);

#endif