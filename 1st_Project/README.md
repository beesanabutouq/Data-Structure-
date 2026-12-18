# Airport Air Traffic Control (ATC) Simulator

**Course:** Data Structures · Language: **C**

A console program that simulates an airport's air traffic control. It manages arriving, departing and emergency flights, handles each flight's passenger list, and keeps a record of completed flights. All data structures are implemented from scratch with dynamic memory (`malloc` / `free`).

## Data Structures Used

| Structure | Used for |
|-----------|----------|
| **Queue** (linked list, front/rear pointers) | Three FIFO queues: arrival, departure and emergency flights. Flights are served in the order they were added. |
| **Singly linked list** | Passengers of each flight, and the list of completed flights (landed / departed / cancelled). |
| **Structs and enums** | `Flight`, `Passenger`, flight type (Arrival / Departure / Emergency) and flight status (Ready / Landed / Departed / Cancelled). |

**Priority rule:** when landing, an emergency flight is always served before any regular arrival.

## Features

1. Load flights and passengers from text files
2. Print all scheduled flights (emergency, arrival, departure)
3. Print the details of a flight by ID, including its passengers
4. Add a new flight
5. Land the next flight (emergency first, then arrival)
6. Depart the next flight
7. Cancel a flight by ID
8. Display the status of all flights (ready, emergency, completed)
9. Manage passengers of a flight: print, add, remove (by passport number)
10. Exit

## Input Files

Place these two files in the same folder as the program. Fields are separated by `;`.

**`flight.txt`** – one flight per line: `ID;Type;Date;Time`

```
F100;Arrival;12-01-2026;10:30
F200;Departure;12-01-2026;11:00
E300;Emergency;12-01-2026;09:15
```

**`passenger.txt`** – one passenger per line: `Name;Passport;FlightID`

```
Ali;P123;F100
Sara;P456;F100
Omar;P789;F200
```

Flight type must be `Arrival`, `Departure` or `Emergency`. Use menu option **1** to load both files.

## How to Run

```bash
gcc main.c -o atc
./atc          # on Windows: atc.exe
```

## Project Structure

```
project1-airport-atc/
├── README.md
├── main.c
├── flight.txt        # input data (flights)
└── passenger.txt     # input data (passengers)
```

## Author
**Beesan Abutouq** – 1230819    
