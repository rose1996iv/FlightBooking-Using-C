#ifndef SYSTEM_H
#define SYSTEM_H

#include "data.h"
#include "auth.h"

typedef struct {
    DataManager dm;
    Auth auth;
} FlightBookingSystem;

void init_system(FlightBookingSystem* system);
Flight* search_flights(FlightBookingSystem* system, const char* query, const char* by, int* count);
void sort_flights(Flight* flights, int count, const char* by);
const Flight* find_flight_by_id(FlightBookingSystem* system, int flight_id);
int book_flight(FlightBookingSystem* system, int flight_id, const char* passenger_name, const char* passenger_email, const char* payment_info);
int cancel_booking(FlightBookingSystem* system, int booking_id);
Booking* get_customer_bookings(FlightBookingSystem* system, int* count);

#endif
