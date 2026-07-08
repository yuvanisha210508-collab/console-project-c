
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOTAL_MOVIES 10
#define TOTAL_SEATS 100
#define TICKET_PRICE 150

typedef struct {
    int movieID;
    char movieName[50];
    int bookedSeats;
    int availableSeats;
    int totalCollection;
} Movie;

Movie movies[TOTAL_MOVIES];
int ticketCounter = 1000;

void initializeMovies();
void mainMenu();
void displayMovies();
void searchMovie();
void bookTicket();
void cancelTicket();
void adminLogin();
void adminMenu();
void updateFile();
void appendHistory(char *record);

int main() {
    initializeMovies();
    mainMenu();
    return 0;
}

void initializeMovies() {
    char names[10][50] = {"Leo", "GOAT", "Master", "Beast", "Varisu", "Sarkar", "Bigil", "Mersal", "Theri", "Kaththi"};
    for(int i = 0; i < TOTAL_MOVIES; i++) {
        movies[i].movieID = 101 + i;
        strcpy(movies[i].movieName, names[i]);
        movies[i].bookedSeats = 0;
        movies[i].availableSeats = TOTAL_SEATS;
        movies[i].totalCollection = 0;
    }
    updateFile();
}

void mainMenu() {
    int choice;
    while(1) {
        system("clear||cls");
        printf("\n===============================\n  MOVIE TICKET BOOKING SYSTEM\n===============================\n\n");
        printf("1. Display Movies\n2. Search Movie\n3. Book Ticket\n4. Cancel Ticket\n5. Admin Login\n6. Exit\n\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch(choice) {
            case 1: displayMovies(); break;
            case 2: searchMovie(); break;
            case 3: bookTicket(); break;
            case 4: cancelTicket(); break;
            case 5: adminLogin(); break;
            case 6: printf("\nThank you!\n"); exit(0);
            default: printf("\nInvalid choice!\n");
        }
        printf("\nPress Enter..."); getchar(); getchar();
    }
}

void displayMovies() {
    system("clear||cls");
    printf("\n%-10s %-15s %-15s %-10s\n", "Movie ID", "Movie Name", "Available", "Price");
    printf("--------------------------------------------------------\n");
    for(int i = 0; i < TOTAL_MOVIES; i++) {
        printf("%-10d %-15s %-15d Rs.%-7d\n", movies[i].movieID, movies[i].movieName, movies[i].availableSeats, TICKET_PRICE);
    }
}

void searchMovie() {
    int id, found = 0;
    system("clear||cls");
    printf("\nEnter Movie ID: ");
    scanf("%d", &id);
    for(int i = 0; i < TOTAL_MOVIES; i++) {
        if(movies[i].movieID == id) {
            printf("\nMovie: %s\nAvailable Seats: %d\n", movies[i].movieName, movies[i].availableSeats);
            found = 1;
            break;
        }
    }
    if(!found) printf("\nMovie not found!\n");
}

void bookTicket() {
    char name[50];
    int id, tickets, found = 0, idx;
    system("clear||cls");
    printf("\nEnter Customer Name: ");
    scanf(" %[^\n]s", name);
    printf("Enter Movie ID: ");
    scanf("%d", &id);
    printf("Enter Number of Tickets: ");
    scanf("%d", &tickets);
    
    for(int i = 0; i < TOTAL_MOVIES; i++) {
        if(movies[i].movieID == id) {
            found = 1;
            idx = i;
            break;
        }
    }
    
    if(!found) {
        printf("\nInvalid Movie ID!\n");
        return;
    }
    if(tickets <= 0 || tickets > movies[idx].availableSeats) {
        printf("\nInvalid ticket count or insufficient seats!\n");
        return;
    }
    
    movies[idx].bookedSeats += tickets;
    movies[idx].availableSeats -= tickets;
    movies[idx].totalCollection += (tickets * TICKET_PRICE);
    ticketCounter++;
    
    int total = tickets * TICKET_PRICE;
    printf("\n========== RECEIPT ==========\n");
    printf("Ticket Number: %d\n", ticketCounter);
    printf("Customer: %s\n", name);
    printf("Movie: %s\n", movies[idx].movieName);
    printf("Tickets: %d\n", tickets);
    printf("Price/Ticket: Rs.%d\n", TICKET_PRICE);
    printf("Total: Rs.%d\n", total);
    printf("=============================\n");
    printf("Thank You! Enjoy the Movie!\n");
    
    char record[200];
    sprintf(record, "\n--- BOOKING ---\nTicket: %d\nCustomer: %s\nMovie: %s\nTickets: %d\nAmount: Rs.%d\n", ticketCounter, name, movies[idx].movieName, tickets, total);
    appendHistory(record);
    updateFile();
}

void cancelTicket() {
    int id, tickets, found = 0, idx;
    system("clear||cls");
    printf("\nEnter Movie ID: ");
    scanf("%d", &id);
    printf("Enter Tickets to Cancel: ");
    scanf("%d", &tickets);
    
    for(int i = 0; i < TOTAL_MOVIES; i++) {
        if(movies[i].movieID == id) {
            found = 1;
            idx = i;
            break;
        }
    }
    
    if(!found || tickets <= 0 || tickets > movies[idx].bookedSeats) {
        printf("\nInvalid cancellation!\n");
        return;
    }
    
    movies[idx].bookedSeats -= tickets;
    movies[idx].availableSeats += tickets;
    movies[idx].totalCollection -= (tickets * TICKET_PRICE);
    
    int refund = tickets * TICKET_PRICE;
    printf("\nCancelled successfully!\nRefund: Rs.%d\n", refund);
    
    char record[200];
    sprintf(record, "\n--- CANCELLATION ---\nMovie: %s\nTickets: %d\nRefund: Rs.%d\n", movies[idx].movieName, tickets, refund);
    appendHistory(record);
    updateFile();
}

void adminLogin() {
    char user[50], pass[50];
    system("clear||cls");
    printf("\n=== ADMIN LOGIN ===\n");
    printf("Username: ");
    scanf("%s", user);
    printf("Password: ");
    scanf("%s", pass);
    
    if(strcmp(user, "admin") == 0 && strcmp(pass, "101525") == 0) {
        printf("\nLogin Successful!\n");
        getchar(); getchar();
        adminMenu();
    } else {
        printf("\nAccess Denied!\n");
    }
}

void adminMenu() {
    int choice;
    while(1) {
        system("clear||cls");
        printf("\n=== ADMIN PANEL ===\n");
        printf("1. Total Collection\n2. Movie Wise Collection\n3. Available Seats\n4. Booking History\n5. Logout\n\n");
        printf("Choice: ");
        scanf("%d", &choice);
        
        if(choice == 1) {
            int total = 0;
            for(int i = 0; i < TOTAL_MOVIES; i++) total += movies[i].totalCollection;
            printf("\nTotal Collection: Rs.%d\n", total);
        } else if(choice == 2) {
            printf("\n%-15s %-10s %-10s\n", "Movie", "Booked", "Collection");
            for(int i = 0; i < TOTAL_MOVIES; i++)
                printf("%-15s %-10d Rs.%-7d\n", movies[i].movieName, movies[i].bookedSeats, movies[i].totalCollection);
        } else if(choice == 3) {
            FILE *fp = fopen("AvailableSeats.txt", "r");
            if(fp) {
                char line[100];
                while(fgets(line, 100, fp)) printf("%s", line);
                fclose(fp);
            }
        } else if(choice == 4) {
            FILE *fp = fopen("BookingHistory.txt", "r");
            if(fp) {
                char line[200];
                while(fgets(line, 200, fp)) printf("%s", line);
                fclose(fp);
            } else printf("\nNo history!\n");
        } else if(choice == 5) {
            return;
        }
        printf("\nPress Enter..."); getchar(); getchar();
    }
}

void updateFile() {
    FILE *fp = fopen("AvailableSeats.txt", "w");
    if(fp) {
        fprintf(fp, "%-10s %-15s %-10s\n", "Movie ID", "Movie", "Available");
        for(int i = 0; i < TOTAL_MOVIES; i++)
            fprintf(fp, "%-10d %-15s %-10d\n", movies[i].movieID, movies[i].movieName, movies[i].availableSeats);
        fclose(fp);
    }
}

void appendHistory(char *record) {
    FILE *fp = fopen("BookingHistory.txt", "a");
    if(fp) {
        fprintf(fp, "%s", record);
        fclose(fp);
    }
}


