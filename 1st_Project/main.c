//beesan azmi abutouq
//1230819
//sec:1
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct passengerNode{//link list of passenger to reserving passenger
    char name[100];
    char passport[50];
    struct passengerNode *next;
} Passenger;

typedef enum{//enum:to resreving variable from the same kind to make dealing with them easier
    TYPE_ARRIVAL = 1,
    TYPE_DEPARTURE = 2,
    TYPE_EMERGENCY = 3
} FlightType;

typedef enum{// to resarving the states cases "its like when i define a new variables of the link list type"
    STATUS_READY = 0,
    STATUS_LANDED = 1,
    STATUS_DEPARTED = 2,
    STATUS_CANCELLED = 3
} FlightStatus;

typedef struct flightNode{// define the link list of the flight
    char id[20];
    FlightType type;
    char date[20];
    char time[20];
    FlightStatus status;
    Passenger *passengers;
    struct flightNode *next;//pointer point to the next node of the flight
} Flight;

typedef struct{//queue of the flights :first and final flight
    Flight *front;
    Flight *rear;
} FlightQueue;

FlightQueue arrivalQueue;// first arrival flight in is first arrival flight will out
FlightQueue departureQueue;
FlightQueue emergencyQueue;
Flight *completedFlightsHead = NULL;

void initQueue(FlightQueue *q){//queue body decliration
    q->front = q->rear = NULL;
}

int isQueueEmpty(FlightQueue *q){//cheaking if it empty or not to make the dealing with it easier when adding or delete
    return (q->front == NULL);
}

void enqueueFlight(FlightQueue *q, Flight *f){//this function to add in the last of the queue
    f->next = NULL;
    if (q->rear == NULL){//if the queue is null i'll add in the first node so it will be the last one :adding in the beginning
        q->front = q->rear = f;
    }
    else{// adding after final one
        q->rear->next = f;
        q->rear = f;
    }
}

Flight *dequeueFlight(FlightQueue *q){//to take the first flight in the queue
    if (isQueueEmpty(q))
        return NULL;
    Flight *f = q->front; //decluration of flight to save 1st element in it
    q->front = q->front->next;
    if (q->front == NULL) //resarving the first element in the queue in the flight
     q->rear = NULL;
    f->next = NULL;
    return f;
}

void addFlightToCompleted(Flight *f){//to save the link list completed after done the operation
    f->next = NULL;
    if (completedFlightsHead == NULL){// add in the first if queue is empty
        completedFlightsHead = f;
    }
    else{// to add after the last flight
        Flight *p = completedFlightsHead;
        while (p->next != NULL) p = p->next;
        p->next = f;
    }
}

FlightType parseFlightType(char *state)//save the flights in the right type of the state
{
    if (strcmp(state, "Arrival") == 0)
        return TYPE_ARRIVAL;
    if (strcmp(state, "Departure") == 0)
        return TYPE_DEPARTURE;
    return TYPE_EMERGENCY;
}

const char *typeToString(FlightType t){//constant function to resarving the flight type
    switch (t)
    {
    case TYPE_ARRIVAL:
        return "Arrival";
    case TYPE_DEPARTURE:
        return "Departure";
    case TYPE_EMERGENCY:
        return "Emergency";
    default:
        return "";
    }
}
const char *statusToString(FlightStatus s){
    switch (s)
    {
    case STATUS_READY:
        return "Ready";
    case STATUS_LANDED:
        return "Landed";
    case STATUS_DEPARTED:
        return "Departed";
    case STATUS_CANCELLED:
        return "Cancelled";
    default:
        return "";
    }
}

Passenger *createPassenger(char name[], char passport[]){//cearte a passenger
    Passenger *p = (Passenger *)malloc(sizeof(Passenger));
    if (!p)// to be sure that the resareved space is sutable
    {
        printf("Passenger Out of memory \n");
        return NULL;
    }
    strcpy(p->name, name);
    strcpy(p->passport, passport);
    p->next = NULL;//to make it conect with the next passenger
    return p;
}

void addPassengerToFlight(Flight *f, char name[], char passport[]){
    Passenger *p = createPassenger(name, passport);

    if (f->passengers == NULL){// in this case i'll resarving it in the first node
        f->passengers = p;
    }
    else{// reserving after the last node of passenger
        Passenger *q = f->passengers;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

int countPassengers(Passenger *head){// to count how many passengers are there ?
    int c = 0;
    Passenger *p = head;
    while (p != NULL)
    {
        c++;
        p = p->next;
    }
    return c;
}

void printPassengers(Passenger *head){//printing passenger
    if (head == NULL)
    {
        printf("No passengers.\n");
        return;
    }
    Passenger *p = head;
    while (p != NULL)
    {
        printf("  Name: %s\t, Passport: %s\n", p->name, p->passport);
        p = p->next;
    }
}

Flight *findFlightById(char id[]){// to find the needed flight due to the specific id
    Flight *queues[] = {arrivalQueue.front, departureQueue.front, emergencyQueue.front, completedFlightsHead};
    for (int i = 0; i < 4; i++){
        Flight *p = queues[i];
        while (p != NULL){ //while loop to check each flight in the queue
            if (strcmp(p->id, id) == 0)
                return p;
            p = p->next;
        }
    }
    return NULL;
}

Flight *createFlight(char id[], FlightType type, char date[], char time[]){// to ceat new flight
    Flight *f = (Flight*)malloc(sizeof(Flight));
    strcpy(f->id, id);
    f->type = type;
    strcpy(f->date, date);
    strcpy(f->time, time);
    f->status = STATUS_READY;
    f->passengers = NULL;
    f->next = NULL;
    return f;
}

void readFlightsFromFile(){//reding the flights from the file
    FILE *fp = fopen("flight.txt", "r");
    if (!fp){// to check if the file is exist or not
        printf("Cannot open flights.txt\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), fp)){
        if (strlen(line) <= 1)
            continue;
        char *id = strtok(line, ";");
        char *state = strtok(NULL, ";");
        char *date = strtok(NULL, ";");
        char *time = strtok(NULL, ";");
        if (!id || !state || !date || !time) continue;

        while (*id == ' ') id++;// to removing the spaces in the line
        while (*state == ' ') state++;
        while (*date == ' ') date++;
        while (*time == ' ') time++;

        FlightType t = parseFlightType(state);//to changing the state to constant string
        Flight *f = createFlight(id, t, date, time);
        switch(t){// to saving it in the correct queue
        case TYPE_ARRIVAL:
            enqueueFlight(&arrivalQueue, f);
            break;
        case TYPE_DEPARTURE:
            enqueueFlight(&departureQueue, f);
            break;
        case TYPE_EMERGENCY:
            enqueueFlight(&emergencyQueue, f);
            break;
        }
    }

    fclose(fp);
    printf("Flights loaded \n");
}

void readPassengersFromFile(){//to read the passenger information
    FILE *fp = fopen("passenger.txt", "r");
    if (!fp)
    {
        printf("Cannot open passengers.txt\n");
        return;
    }

    char line[200];
    while (fgets(line, sizeof(line), fp)){
        if (strlen(line) <= 1) continue;//if the line is null i'll ignore it
        char *name = strtok(line, ";");
        char *passport = strtok(NULL, ";");
        char *flightId = strtok(NULL, ";");
        flightId[strcspn(flightId, " \n")] = '\0';
        if (!name || !passport || !flightId) continue;
        while (*name == ' ') name++;// to remove the spaces from the line
        while (*passport == ' ') passport++;
        while (*flightId == ' ') flightId++;

        Flight *f = findFlightById(flightId);
        if (f) addPassengerToFlight(f, name, passport);
    }

    fclose(fp);
    printf("Passengers loaded successfully\n");
}

void printQueueFlightsSummary(FlightQueue *q, char title[]){
    printf("%s\n", title);
    if (isQueueEmpty(q))
    {
        printf("No flights to print them .\n");
        return;
    }

    Flight *p = q->front;
    while (p != NULL)
    {
        printf("%s | %s | %s | %s | Passengers: %d\n",
               p->id, typeToString(p->type), p->date, p->time, countPassengers(p->passengers));
        p = p->next;
    }
}

void printAllFlights(){//print all the flights in the queue
    printf("\nScheduled Flights\n");
    printQueueFlightsSummary(&emergencyQueue, "Emergency Flights");
    printQueueFlightsSummary(&arrivalQueue, "Arrival Flights");
    printQueueFlightsSummary(&departureQueue, "Departure Flights");
}

void printFlightDetail(){//print the flight according to the id
    char id[20];
    printf("Enter flight ID: ");
    scanf("%s", id);
    Flight *f = findFlightById(id);
    if (!f)
    {
        printf("Flight with this id  not found.\n");
        return;
    }

    printf("Flight ID: %s\nType: %s\nDate: %s\nTime: %s\nStatus: %s\nPassengers (%d):\n",
           f->id, typeToString(f->type), f->date, f->time, statusToString(f->status),
           countPassengers(f->passengers));
    printPassengers(f->passengers);
}

FlightType selectFlightType(int typeChoice){// to select type by the choice
    switch(typeChoice)
    {
    case 1:
        return TYPE_ARRIVAL;
    case 2:
        return TYPE_DEPARTURE;
    case 3:
        return TYPE_EMERGENCY;
    default:
        return TYPE_ARRIVAL;
    }
}

void addNewFlightMenu(){//adding the flight to the flights
    char id[20], date[20], time[20];
    int typeChoice;

    printf("Enter flight ID: ");
    scanf("%s", id);
    if (findFlightById(id))
    {
        printf("Flight ID exists.\n");
        return;
    }

    printf("Enter type (1=Arrival, 2=Departure, 3=Emergency): ");
    scanf("%d", &typeChoice);
    FlightType t = selectFlightType(typeChoice);

    printf("Enter date (DD-MM-YYYY): ");
    scanf("%s", date);
    printf("Enter time (HH:MM): ");
    scanf("%s", time);

    Flight *f = createFlight(id, t, date, time);

    switch(t){// to decleare the type and return it as costant
    case TYPE_ARRIVAL:
        enqueueFlight(&arrivalQueue, f);
        break;
    case TYPE_DEPARTURE:
        enqueueFlight(&departureQueue, f);
        break;
    case TYPE_EMERGENCY:
        enqueueFlight(&emergencyQueue, f);
        break;
    }

    printf("Flight added successfully.\n");
}

void landFlight(){// landing the flights according to the state
    Flight *f = NULL;
    if (!isQueueEmpty(&emergencyQueue)) // if emergency i'll return
        f = dequeueFlight(&emergencyQueue);
    else if (!isQueueEmpty(&arrivalQueue))// if there aren't emergency i'll return the arrival
     f = dequeueFlight(&arrivalQueue);

    if (!f){
        printf("No arrival/emergency flights to land.\n");
        return;
    }

    f->status = STATUS_LANDED;
    addFlightToCompleted(f);// to add the flight to the completed flights
    printf("%s %s landed\n", f->id, typeToString(f->type));
}

void departFlight(){// depart the flight
    Flight *f = NULL;
    if (!isQueueEmpty(&departureQueue)) f = dequeueFlight(&departureQueue);

    if (!f)
    {
        printf("No departure flights to depart.\n");
        return;
    }

    f->status = STATUS_DEPARTED;
    addFlightToCompleted(f);
    printf("%s Departed\n", f->id);
}

void cancelFlight(FlightQueue *q, char id[]){//canceled the flights due to the id
    Flight *curr = q->front;
    Flight *prev = NULL;
    while (curr)
    {
        if (strcmp(curr->id, id) == 0)
        {
            if (!prev) q->front = curr->next;
            else prev->next = curr->next;
            if (curr == q->rear) q->rear = prev;
            curr->next = NULL;
            curr->status = STATUS_CANCELLED;
            addFlightToCompleted(curr);
            printf("Flight %s cancelled.\n", id);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void cancelFlightMenu(){// canceled the state flight due to the id
    char id[20];
    printf("Enter flight ID to cancel: ");
    scanf("%s", id);
    cancelFlight(&emergencyQueue, id);
    cancelFlight(&arrivalQueue, id);
    cancelFlight(&departureQueue, id);
}

void managePassengersMenu(){// the 9 options
    int choice;
    char id[20];
    printf("1) Print passengers\n2) Add passenger\n3) Remove passenger\nChoose: ");
    scanf("%d", &choice);

    printf("Enter flight ID: ");
    scanf("%s", id);
    Flight *f = findFlightById(id);
    if (!f)
    {
        printf("Flight not found.\n");
        return;
    }

    switch(choice)
    {
    case 1:
        printPassengers(f->passengers);
        break;
    case 2:
    {
        char name[100], passport[50];
        printf("Enter passenger name: ");
        scanf("%s", name);
        printf("Enter passport: ");
        scanf("%s", passport);
        addPassengerToFlight(f, name, passport);
        printf("Passenger added successfully.\n");
        break;
    }
    case 3:
    {
        char passport[50];
        printf("Enter passport to remove: ");
        scanf("%s", passport);
        Passenger *curr = f->passengers, *prev = NULL;
        int found=0;
        while(curr)
        {
            if(strcmp(curr->passport, passport)==0)
            {
                if(!prev) f->passengers = curr->next;
                else prev->next = curr->next;
                free(curr);
                found=1;
                break;
            }
            prev = curr;
            curr = curr->next;
        }
        if(found) printf("Passenger removed successfully.\n");
        else printf("Passenger not found.\n");
        break;
    }
    default:
        printf("Invalid choice!\n");
    }
}

void displayFlightStatus(){//
    printf("\n******** Ready to land/depart ********n");
    printQueueFlightsSummary(&arrivalQueue, "Arrival Flights");
    printQueueFlightsSummary(&departureQueue, "Departure Flights");
    printf("\n******** Emergency Flights ********n");
    printQueueFlightsSummary(&emergencyQueue, "Emergency Flights");
    printf("\n******** Departed / Landed / Cancelled ********n");
    if (!completedFlightsHead) printf("No completed flights.\n");
    else
    {
        Flight *p = completedFlightsHead;
        while (p)
        {
            printf("%s | %s | %s | Passengers: %d\n",
                   p->id, typeToString(p->type), statusToString(p->status),
                   countPassengers(p->passengers));
            p = p->next;
        }
    }
}

void printMenu(){// to print the menue of all services
    printf("\nAirports Air Traffic Control contain this services :\n");
    printf("1. Read files (flights/passengers)\n");
    printf("2. Print flights\n");
    printf("3. Print flight details\n");
    printf("4. Add new flight\n");
    printf("5. Land next flight\n");
    printf("6. Depart next flight\n");
    printf("7. Cancel flight\n");
    printf("8. Display status\n");
    printf("9. Manage passengers\n");
    printf("10. Exit\n");
    printf("Choice number of suvices please : ");
}

int main(){
    int choice = 0;
    initQueue(&arrivalQueue);
    initQueue(&departureQueue);
    initQueue(&emergencyQueue);
    printf("Welcome to the Airport ATS simulator...\n");

    do
    {
        printMenu();
        scanf("%d", &choice);
        switch(choice)
        {
        case 1:
            readFlightsFromFile();
            readPassengersFromFile();
            break;
        case 2:
            printAllFlights();
            break;
        case 3:
            printFlightDetail();
            break;
        case 4:
            addNewFlightMenu();
            break;
        case 5:
            landFlight();
            break;
        case 6:
            departFlight();
            break;
        case 7:
            cancelFlightMenu();
            break;
        case 8:
            displayFlightStatus();
            break;
        case 9:
            managePassengersMenu();
            break;
        case 10:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid option!\n");
        }
    }
    while(choice != 10);

    return 0;
}
