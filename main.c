#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "system.h"

void clear_input() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void format_flight_datetime(const char* raw, char* date, size_t date_size, char* time, size_t time_size) {
    const char* separator = strchr(raw, 'T');
    if (!separator) {
        snprintf(date, date_size, "%s", raw);
        snprintf(time, time_size, "N/A");
        return;
    }

    int date_length = (int)(separator - raw);
    snprintf(date, date_size, "%.*s", date_length, raw);
    snprintf(time, time_size, "%s", separator + 1);
}

void print_flight_result(const Flight* flight, int result_number) {
    char departure_date[20];
    char departure_time[20];
    char arrival_date[20];
    char arrival_time[20];
    format_flight_datetime(flight->departure_time, departure_date, sizeof(departure_date), departure_time, sizeof(departure_time));
    format_flight_datetime(flight->arrival_time, arrival_date, sizeof(arrival_date), arrival_time, sizeof(arrival_time));

    if (result_number > 0) {
        printf("\n%d. Flight ID: %d | Flight No: %s | Price: %.2f USD\n",
               result_number,
               flight->flight_id,
               flight->number,
               flight->price);
    } else {
        printf("\nFlight ID: %d | Flight No: %s | Price: %.2f USD\n",
               flight->flight_id,
               flight->number,
               flight->price);
    }
    printf("   Departure   : %s | Date: %s | Time: %s\n",
           flight->source,
           departure_date,
           departure_time);
    printf("   Destination : %s | Date: %s | Time: %s\n",
           flight->destination,
           arrival_date,
           arrival_time);
    printf("   Duration    : %s\n", flight->duration);
}

void print_booking_result(FlightBookingSystem* system, const Booking* booking) {
    const Flight* flight = find_flight_by_id(system, booking->flight_id);
    printf("\nBooking ID: %d | Flight ID: %d | Passenger: %s | Status: %s\n",
           booking->booking_id,
           booking->flight_id,
           booking->passenger_name,
           booking->status);

    if (flight) {
        print_flight_result(flight, 0);
    }
}

int main() {
    FlightBookingSystem system;
    init_system(&system);
    char choice[10];
    while (1) {
        if (!system.auth.current_customer) {
            printf("\n1. Register\n2. Login\n3. Exit\nChoose: ");
            fgets(choice, sizeof(choice), stdin);
            choice[strcspn(choice, "\n")] = 0;
            if (strcmp(choice, "1") == 0) {
                char name[50], email[50], password[50];
                printf("Name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = 0;
                printf("Email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;
                printf("Password: ");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = 0;
                if (register_customer(&system.auth, name, email, password)) {
                    printf("Registered\n");
                } else {
                    printf("Email exists\n");
                }
            } else if (strcmp(choice, "2") == 0) {
                char email[50], password[50];
                printf("Email: ");
                fgets(email, sizeof(email), stdin);
                email[strcspn(email, "\n")] = 0;
                printf("Password: ");
                fgets(password, sizeof(password), stdin);
                password[strcspn(password, "\n")] = 0;
                if (login(&system.auth, email, password)) {
                    printf("Logged in\n");
                } else {
                    printf("Invalid\n");
                }
            } else if (strcmp(choice, "3") == 0) {
                exit(0);
            }
        } else {
            printf("\nWelcome, %s!\n", system.auth.current_customer->name);
            printf("1. Search Flights\n2. Book Flight\n3. View Bookings\n4. Cancel Booking\n5. Logout\nChoose: ");
            fgets(choice, sizeof(choice), stdin);
            choice[strcspn(choice, "\n")] = 0;
            if (strcmp(choice, "1") == 0) {
                char query[50], by[20], sort_by[20];
                printf("Query (Flight ID, flight number, or place. Press Enter to show all): ");
                fgets(query, sizeof(query), stdin);
                query[strcspn(query, "\n")] = 0;
                printf("By (place/source/destination/number/id, or press Enter for any): ");
                fgets(by, sizeof(by), stdin);
                by[strcspn(by, "\n")] = 0;
                int count;
                Flight* flights = search_flights(&system, query, by, &count);
                if (count == 0) {
                    printf("No flights found\n");
                    continue;
                }
                printf("Sort by (departure_time/price): ");
                fgets(sort_by, sizeof(sort_by), stdin);
                sort_by[strcspn(sort_by, "\n")] = 0;
                sort_flights(flights, count, sort_by);
                for (int i = 0; i < count; i++) {
                    print_flight_result(&flights[i], i + 1);
                }

                printf("Book from these search results? (y/n): ");
                fgets(choice, sizeof(choice), stdin);
                choice[strcspn(choice, "\n")] = 0;
                if (strcmp(choice, "y") == 0 || strcmp(choice, "Y") == 0) {
                    int result_choice;
                    char passenger_name[50], passenger_email[50], payment_info[100];
                    printf("Enter result number: ");
                    scanf("%d", &result_choice);
                    clear_input();

                    if (result_choice < 1 || result_choice > count) {
                        printf("Invalid result number\n");
                        continue;
                    }

                    printf("Selected Flight:\n");
                    print_flight_result(&flights[result_choice - 1], result_choice);
                    printf("Passenger Name: ");
                    fgets(passenger_name, sizeof(passenger_name), stdin);
                    passenger_name[strcspn(passenger_name, "\n")] = 0;
                    printf("Passenger Email: ");
                    fgets(passenger_email, sizeof(passenger_email), stdin);
                    passenger_email[strcspn(passenger_email, "\n")] = 0;
                    printf("Payment Info: ");
                    fgets(payment_info, sizeof(payment_info), stdin);
                    payment_info[strcspn(payment_info, "\n")] = 0;

                    if (book_flight(&system, flights[result_choice - 1].flight_id, passenger_name, passenger_email, payment_info)) {
                        printf("Booked flight ID %d successfully\n", flights[result_choice - 1].flight_id);
                    } else {
                        printf("Failed to book selected flight\n");
                    }
                }
            } else if (strcmp(choice, "2") == 0) {
                int flight_id;
                char passenger_name[50], passenger_email[50], payment_info[100];
                printf("Flight ID (use the ID from Search Flights): ");
                scanf("%d", &flight_id);
                clear_input();
                const Flight* selected_flight = find_flight_by_id(&system, flight_id);
                if (!selected_flight) {
                    printf("Flight ID not found\n");
                    continue;
                }
                printf("Selected Flight:\n");
                print_flight_result(selected_flight, 0);
                printf("Passenger Name: ");
                fgets(passenger_name, sizeof(passenger_name), stdin);
                passenger_name[strcspn(passenger_name, "\n")] = 0;
                printf("Passenger Email: ");
                fgets(passenger_email, sizeof(passenger_email), stdin);
                passenger_email[strcspn(passenger_email, "\n")] = 0;
                printf("Payment Info: ");
                fgets(payment_info, sizeof(payment_info), stdin);
                payment_info[strcspn(payment_info, "\n")] = 0;
                if (book_flight(&system, flight_id, passenger_name, passenger_email, payment_info)) {
                    printf("Booked\n");
                } else {
                    printf("Failed\n");
                }
            } else if (strcmp(choice, "3") == 0) {
                int count;
                Booking* bookings = get_customer_bookings(&system, &count);
                if (count == 0) {
                    printf("No bookings\n");
                } else {
                    for (int i = 0; i < count; i++) {
                        print_booking_result(&system, &bookings[i]);
                    }
                }
            } else if (strcmp(choice, "4") == 0) {
                int booking_id;
                printf("Booking ID: ");
                scanf("%d", &booking_id);
                clear_input();
                if (cancel_booking(&system, booking_id)) {
                    printf("Cancelled\n");
                } else {
                    printf("Failed\n");
                }
            } else if (strcmp(choice, "5") == 0) {
                logout(&system.auth);
                printf("Logged out\n");
            }
        }
    }
    return 0;
}
