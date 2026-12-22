/* Hostel Washing Machine Slot Booking 
/* 1 Machine accomodated for 1 room for 24 hours on tht day itself. 
#include <stdio.h>

#define SLOTS    8      /* 4 PM to 12 AM */
#define MIN_ROOM 101
#define MAX_ROOM 500

int total_made = 0;   /* global: bookings made */

/* ----- function prototypes ----- */
void show_menu(void);
int read_int(const char msg[], int low,
             int high);
void show_slots(int booked[], int n);
int find_booking(int booked[], int n, int room);
int book_slot(int booked[], int n,
              int slot, int room);
int cancel_booking(int booked[], int n, int room);
void slot_summary(int booked[], int n,
                  int *count, int *first_free);
void book_menu(int booked[]);
void cancel_menu(int booked[]);
void summary_menu(int booked[]);

int main(void) {
    int booked[SLOTS] = {0};    /* 0 = free */
    int choice;

    do {
        show_menu();
        choice = read_int("Enter choice (1-5): ",
                          1, 5);
        switch (choice) {
        case 1: show_slots(booked, SLOTS); break;
        case 2: book_menu(booked);         break;
        case 3: cancel_menu(booked);       break;
        case 4: summary_menu(booked);      break;
        case 5: printf("Thank you!\n");    break;
        }
    } while (choice != 5);
    return 0;
}

void show_menu(void) {
    printf("\n== Washing Machine Booking ==\n");
    printf("1. View slots\n2. Book a slot\n");
    printf("3. Cancel booking\n");
    printf("4. Slot summary\n");
    printf("5. Exit\n");
}

/* Reads an int in [low, high]; repeats
   until the input is valid */
int read_int(const char msg[], int low,
             int high) {
    int value, ok;

    do {
        printf("%s", msg);
        ok = scanf("%d", &value);
        while (getchar() != '\n')
            ;              /* clear buffer */
        if (ok != 1 || value < low ||
            value > high) {
            printf("Invalid input! ");
            printf("Enter %d to %d.\n",
                   low, high);
            ok = 0;
        }
    } while (ok != 1);
    return value;
}

/* Prints every slot: time and status */
void show_slots(int booked[], int n) {
    int i, start;

    printf("\nSlot  Time         Status\n");
    for (i = 0; i < n; i++) {
        start = 16 + i;     /* slot 1 = 16:00 */
        printf("%-5d %02d:00-%02d:00  ",
               i + 1, start, (start + 1) % 24);
        if (booked[i] == 0)
            printf("Free\n");
        else
            printf("Booked (Room %d)\n",
                   booked[i]);
    }
}

/* Returns the room's slot, or 0 if none */
int find_booking(int booked[], int n,
                 int room) {
    int i;

    for (i = 0; i < n; i++)
        if (booked[i] == room)
            return i + 1;
    return 0;
}

/* 1 = booked, 0 = slot taken,
   -1 = this room already has a slot */
int book_slot(int booked[], int n,
              int slot, int room) {
    if (find_booking(booked, n, room))
        return -1;
    if (booked[slot - 1] != 0)
        return 0;
    booked[slot - 1] = room;
    total_made++;
    return 1;
}

/* Frees the room's slot; returns it or 0 */
int cancel_booking(int booked[], int n,
                   int room) {
    int slot = find_booking(booked, n, room);

    if (slot != 0)
        booked[slot - 1] = 0;
    return slot;
}

/* Call by reference: returns two values */
void slot_summary(int booked[], int n,
                  int *count, int *first_free) {
    int i;
    *count = 0;
    *first_free = 0;
    for (i = 0; i < n; i++) {
        if (booked[i] != 0)
            (*count)++;
        else if (*first_free == 0)
            *first_free = i + 1;
    }
}

void summary_menu(int booked[]) {
    int count, first_free;
    slot_summary(booked, SLOTS, &count,
                 &first_free);
    printf("Booked: %d  Free: %d  Made: %d\n",
           count, SLOTS - count, total_made);
    if (first_free != 0)
        printf("Next free slot: %d\n",
               first_free);
    else
        printf("All slots are full!\n");
}

void book_menu(int booked[]) {
    int room = read_int(
        "Enter room number (101-500): ",
        MIN_ROOM, MAX_ROOM);
    int slot = read_int(
        "Enter slot number (1-8): ", 1, SLOTS);
    int result = book_slot(booked, SLOTS,
                           slot, room);

    if (result == 1)
        printf("Slot %d booked for Room %d.\n",
               slot, room);
    else if (result == 0)
        printf("Slot %d is already taken!\n",
               slot);
    else
        printf("Room %d already has a slot.\n",
               room);
}

void cancel_menu(int booked[]) {
    int room = read_int(
        "Enter room number (101-500): ",
        MIN_ROOM, MAX_ROOM);
    int slot = cancel_booking(booked, SLOTS,
                              room);

    if (slot != 0)
        printf("Slot %d cancelled: Room %d\n",
               slot, room);
    else
        printf("Room %d has no booking.\n",
               room);
}
