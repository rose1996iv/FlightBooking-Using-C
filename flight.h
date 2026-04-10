#ifndef FLIGHT_H
#define FLIGHT_H

typedef struct {
    int flight_id;
    char number[10];
    char source[50];
    char destination[50];
    char departure_time[20];
    char arrival_time[20];
    char duration[20];
    float price;
} Flight;

#endif
