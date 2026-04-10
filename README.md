# Flight Booking System Using C

A simple console-based Flight Booking System written in C.

This project allows a user to:

- register and log in
- search flights by `Flight ID`, `flight number`, `source`, or `destination`
- view departure date/time and destination date/time
- book a flight from the search results
- view personal bookings
- cancel a booking

Important:

- this version does **not** use file handling
- sample flights are stored in memory
- bookings and accounts are available only while the program is running

## Preview

- Video preview: [Watch `Preview.mp4`](./Preview.mp4)
- Windows executable: [`flight_booking.exe`](./flight_booking.exe)

### Console Preview

```text
1. Search Flights
2. Book Flight
3. View Bookings
4. Cancel Booking
5. Logout
Choose: 1

Query: 102
By: id

1. Flight ID: 102 | Flight No: 8M-305 | Price: 265.00 USD
   Departure   : Yangon (RGN) | Date: 2026-04-10 | Time: 09:20
   Destination : Singapore (SIN) | Date: 2026-04-10 | Time: 12:35
   Duration    : 3h 15m
```

## Existing Sample Flights

| Flight ID | Flight No | From | To | Departure | Arrival | Duration |
| --- | --- | --- | --- | --- | --- | --- |
| 101 | 8M-201 | Yangon (RGN) | Bangkok (BKK) | 2026-04-10 06:30 | 2026-04-10 08:15 | 1h 45m |
| 102 | 8M-305 | Yangon (RGN) | Singapore (SIN) | 2026-04-10 09:20 | 2026-04-10 12:35 | 3h 15m |
| 103 | 8M-417 | Mandalay (MDL) | Bangkok (BKK) | 2026-04-10 14:10 | 2026-04-10 15:55 | 1h 45m |
| 104 | 8M-522 | Yangon (RGN) | Kuala Lumpur (KUL) | 2026-04-11 07:05 | 2026-04-11 10:40 | 3h 35m |
| 105 | 8M-701 | Yangon (RGN) | Dubai (DXB) | 2026-04-11 18:00 | 2026-04-11 23:55 | 5h 55m |

## Quick Start For Windows

If you only want to run the project quickly on Windows:

1. Clone the repository
2. Open the project folder
3. Double-click `flight_booking.exe`

## Beginner Guide (မြန်မာလို)

Computer အခြေခံနည်းနည်းပဲရှိတဲ့သူတွေအတွက် အလွယ်ဆုံးနည်းကို အောက်မှာရေးထားပါတယ်။

### Step 1: Git နဲ့ Project ကို Clone လုပ်ပါ

`Git Bash` သို့မဟုတ် `MSYS2 UCRT64` terminal ကိုဖွင့်ပြီး အောက်က command ကို copy/paste လုပ်ပါ။

```bash
git clone https://github.com/rose1996iv/FlightBooking-Using-C.git
cd FlightBooking-Using-C
```

### Step 2: Project ကို တန်းဖွင့်သုံးချင်ရင်

Windows user ဖြစ်ရင် clone လုပ်ပြီးနောက် `flight_booking.exe` ကိုတန်း run လို့ရပါတယ်။

```bash
./flight_booking.exe
```

### Step 3: Source Code ကနေ Compile လုပ်ချင်ရင်

Windows မှာ `MSYS2 UCRT64` terminal ကိုသုံးတာ အလွယ်ဆုံးပါ။

#### MSYS2 UCRT64 မှာ GCC install လုပ်ရန်

```bash
pacman -S git mingw-w64-ucrt-x86_64-gcc
```

#### Compile လုပ်ရန်

```bash
git clone https://github.com/rose1996iv/FlightBooking-Using-C.git
cd FlightBooking-Using-C
gcc main.c data.c auth.c system.c -o flight_booking.exe
./flight_booking.exe
```

If you see `gcc: command not found`, make sure you opened the `MSYS2 UCRT64` terminal, not normal Command Prompt.

## How To Use

### 1. Register or Login

- choose `1` to register a new account
- choose `2` to log in

### 2. Search Flights

Examples:

- `Query: 102` and `By: id`
- `Query: 8M-305` and `By: number`
- `Query: Yangon` and `By: source`
- `Query: Bangkok` and `By: destination`
- `Query: Singapore` and `By: place`

### 3. Book a Flight

- search flights first
- choose `y` when asked `Book from these search results?`
- enter the result number
- fill in passenger name, email, and payment info

### 4. View Bookings

- choose menu `3`
- your booked flight details will be shown with date, time, and duration

### 5. Cancel a Booking

- choose menu `4`
- enter your `Booking ID`

## Important Note

This project uses **in-memory data only**.

That means:

- when the program is closed, registered users are reset
- when the program is closed, bookings are reset
- this was done intentionally because the project requirement is to avoid file handling

## Project Files

- `main.c` - main menu and user interaction
- `system.c` / `system.h` - search, sort, booking, and booking lookup logic
- `auth.c` / `auth.h` - register, login, logout
- `data.c` / `data.h` - in-memory sample flight data
- `flight.h` - flight structure
- `booking.h` - booking structure
- `customer.h` - customer structure
- `Preview.mp4` - video preview
- `flight_booking.exe` - prebuilt Windows executable

## Build Command

```bash
gcc main.c data.c auth.c system.c -o flight_booking.exe
```

## Author

Created as a C programming project for a Flight Booking System.
