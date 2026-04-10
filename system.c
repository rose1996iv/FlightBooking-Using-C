#include "system.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <ctype.h>

static int contains_ignore_case(const char* text, const char* query) {
    if (query[0] == '\0') {
        return 1;
    }

    for (int i = 0; text[i] != '\0'; i++) {
        int text_index = i;
        int query_index = 0;

        while (text[text_index] != '\0' &&
               query[query_index] != '\0' &&
               tolower((unsigned char)text[text_index]) == tolower((unsigned char)query[query_index])) {
            text_index++;
            query_index++;
        }

        if (query[query_index] == '\0') {
            return 1;
        }
    }

    return 0;
}

void init_system(FlightBookingSystem* system) {
    load_flights(&system->dm);
    load_customers(&system->dm);
    load_bookings(&system->dm);
    init_auth(&system->auth, &system->dm);
}

Flight* search_flights(FlightBookingSystem* system, const char* query, const char* by, int* count) {
    static Flight results[MAX_FLIGHTS];
    *count = 0;
    int query_flight_id = atoi(query);
    int query_is_numeric = query[0] != '\0';
    for (int i = 0; query[i] != '\0'; i++) {
        if (query[i] < '0' || query[i] > '9') {
            query_is_numeric = 0;
            break;
        }
    }

    int search_by_destination = strcmp(by, "destination") == 0;
    int search_by_source = strcmp(by, "source") == 0;
    int search_by_place = strcmp(by, "place") == 0;
    int search_by_number = strcmp(by, "number") == 0;
    int search_by_id = strcmp(by, "id") == 0;
    int search_any = by[0] == '\0' ||
                     (!search_by_destination && !search_by_source && !search_by_place &&
                      !search_by_number && !search_by_id);

    for (int i = 0; i < system->dm.flight_count; i++) {
        Flight* f = &system->dm.flights[i];
        int source_match = contains_ignore_case(f->source, query);
        int destination_match = contains_ignore_case(f->destination, query);
        int place_match = source_match || destination_match;
        int number_match = contains_ignore_case(f->number, query);
        int id_match = query_is_numeric && f->flight_id == query_flight_id;

        if ((search_by_destination && destination_match) ||
            (search_by_source && source_match) ||
            (search_by_place && place_match) ||
            (search_by_number && number_match) ||
            (search_by_id && id_match) ||
            (search_any && (place_match || number_match || id_match))) {
            if (*count < MAX_FLIGHTS) {
                results[*count] = *f;
                (*count)++;
            }
        }
    }
    return results;
}

int compare_departure(const void* a, const void* b) {
    return strcmp(((Flight*)a)->departure_time, ((Flight*)b)->departure_time);
}

int compare_price(const void* a, const void* b) {
    float pa = ((Flight*)a)->price;
    float pb = ((Flight*)b)->price;
    if (pa < pb) return -1;
    if (pa > pb) return 1;
    return 0;
}

void sort_flights(Flight* flights, int count, const char* by) {
    if (strcmp(by, "departure_time") == 0) {
        qsort(flights, count, sizeof(Flight), compare_departure);
    } else if (strcmp(by, "price") == 0) {
        qsort(flights, count, sizeof(Flight), compare_price);
    }
}

const Flight* find_flight_by_id(FlightBookingSystem* system, int flight_id) {
    for (int i = 0; i < system->dm.flight_count; i++) {
        if (system->dm.flights[i].flight_id == flight_id) {
            return &system->dm.flights[i];
        }
    }

    return NULL;
}

int book_flight(FlightBookingSystem* system, int flight_id, const char* passenger_name, const char* passenger_email, const char* payment_info) {
    if (!system->auth.current_customer) return 0;
    if (!find_flight_by_id(system, flight_id)) return 0;
    if (system->dm.booking_count >= MAX_BOOKINGS) return 0;
    Booking* b = &system->dm.bookings[system->dm.booking_count];
    b->booking_id = system->dm.booking_count + 1;
    b->customer_id = system->auth.current_customer->customer_id;
    b->flight_id = flight_id;
    strcpy(b->passenger_name, passenger_name);
    strcpy(b->passenger_email, passenger_email);
    strcpy(b->payment_info, payment_info);
    strcpy(b->status, "confirmed");
    system->dm.booking_count++;
    save_bookings(&system->dm);
    return 1;
}

int cancel_booking(FlightBookingSystem* system, int booking_id) {
    if (!system->auth.current_customer) return 0;
    for (int i = 0; i < system->dm.booking_count; i++) {
        if (system->dm.bookings[i].booking_id == booking_id && system->dm.bookings[i].customer_id == system->auth.current_customer->customer_id) {
            strcpy(system->dm.bookings[i].status, "cancelled");
            save_bookings(&system->dm);
            return 1;
        }
    }
    return 0;
}

Booking* get_customer_bookings(FlightBookingSystem* system, int* count) {
    static Booking results[MAX_BOOKINGS];
    *count = 0;
    if (!system->auth.current_customer) return results;
    for (int i = 0; i < system->dm.booking_count; i++) {
        if (system->dm.bookings[i].customer_id == system->auth.current_customer->customer_id) {
            results[*count] = system->dm.bookings[i];
            (*count)++;
        }
    }
    return results;
}
