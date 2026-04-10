#include "data.h"

static const Flight SAMPLE_FLIGHTS[] = {
    {101, "8M-201", "Yangon (RGN)", "Bangkok (BKK)", "2026-04-10T06:30", "2026-04-10T08:15", "1h 45m", 185.00f},
    {102, "8M-305", "Yangon (RGN)", "Singapore (SIN)", "2026-04-10T09:20", "2026-04-10T12:35", "3h 15m", 265.00f},
    {103, "8M-417", "Mandalay (MDL)", "Bangkok (BKK)", "2026-04-10T14:10", "2026-04-10T15:55", "1h 45m", 210.00f},
    {104, "8M-522", "Yangon (RGN)", "Kuala Lumpur (KUL)", "2026-04-11T07:05", "2026-04-11T10:40", "3h 35m", 245.00f},
    {105, "8M-701", "Yangon (RGN)", "Dubai (DXB)", "2026-04-11T18:00", "2026-04-11T23:55", "5h 55m", 520.00f}
};

void load_flights(DataManager* dm) {
    int sample_count = (int)(sizeof(SAMPLE_FLIGHTS) / sizeof(SAMPLE_FLIGHTS[0]));
    dm->flight_count = sample_count;

    for (int i = 0; i < sample_count; i++) {
        dm->flights[i] = SAMPLE_FLIGHTS[i];
    }
}

void save_flights(DataManager* dm) {
    (void)dm;
}

void load_customers(DataManager* dm) {
    dm->customer_count = 0;
}

void save_customers(DataManager* dm) {
    (void)dm;
}

void load_bookings(DataManager* dm) {
    dm->booking_count = 0;
}

void save_bookings(DataManager* dm) {
    (void)dm;
}
