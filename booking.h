#ifndef BOOKING_H
#define BOOKING_H

typedef struct {
    int booking_id;
    int customer_id;
    int flight_id;
    char passenger_name[50];
    char passenger_email[50];
    char payment_info[100];
    char status[20];
} Booking;

#endif