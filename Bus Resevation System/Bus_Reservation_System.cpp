#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SEAT 30
#define MAX_LENGTH 50
#define FILE_NAME "booking.txt"

typedef struct {
    int seatNum;
    char name[MAX_LENGTH]; // Changed to array to store strings
} TicketBooking;

char ch[4][50] = {"Sajha yatayat", "Kathmandu Express", "Maha-nagar yatayat", "Non-stop express"};
int seat_available[4] = {30, 30, 30, 30}; // Number of seats in each of the buses...

void bus_list_preview();
void menu();
void bus_list();
void ticket_booking();
void check_available();
void ticket_cancel();
void ticket_modify();
void ticket_history();
void close();
void welcome();
void view();

int main() {
    int choice;
    FILE *f;

    f = fopen(FILE_NAME, "a");
    if (f == NULL) {
        printf("Error opening file for writing.\n");
        return 1;
    }
    fclose(f);
    welcome();
    do {
        system("cls");
        printf("\n\n\n");

        menu();
        printf("\t\t\tPlease enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                ticket_booking();
                break;
            case 2:
                check_available();
                printf("\n\nPress any key to exit to the main menu..\n");
                while (getchar() != '\n');
                getchar();
                break;
            case 3:
                ticket_cancel();
                break;
            case 4:
                ticket_modify();
                break;
            case 5:
                ticket_history();
                break;
            case 6:
                close();
                break;
            case 0:
                bus_list();
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);
    return 0;
}

void menu() {
    system("cls");
    printf("====================================== WELCOME TO BUS RESERVATION SYSTEM ======================================\n\n\n");
    printf("                                              What do you want to do? \n\n");
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>[1] Ticket Booking \n");
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>[2] Seat availability \n");
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>[3] Ticket cancellation \n");
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>[4] Ticket modification \n");
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>[5] Ticket history \n");
    printf(">>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>>[6] Exit.\n");
    printf("\n====================================================================================================\n\n");
}

void bus_list() {
    int i;
    printf(" \nWe have these buses in our service.\n");
    for (i = 0; i < 4; i++) {
        printf("%d.%s\n", i + 1, ch[i]);
    }
    printf("\nPress any key to return to the main menu...");
    getchar();
}

void bus_list_preview() {
    int i;
    printf(" \nWe have these buses in our service.\n");
    for (i = 0; i < 4; i++) {
        printf("%d.%s\n", i + 1, ch[i]);
    }
}

void ticket_booking() {
    int bus_num, tick_num, i, res_seat;
    char res_name[MAX_LENGTH];
    system("cls");
    bus_list_preview();
    printf("\n\nWhich bus do you wanna travel.\n");
    scanf("%d", &bus_num);

    if (bus_num < 1 || bus_num > 4) {
        printf("Invalid bus number. Choose from 1 to 4.\n");
        getchar();
        return;
    }
    printf("How many seats would you like to book? ");
    scanf("%d", &tick_num);

    if (tick_num > seat_available[bus_num - 1]) {
        printf("Not enough seats available. Sorry!\n");
        getchar();
        return;
    } else {
        FILE *f = fopen(FILE_NAME,"a");
        if (f == NULL) {
            printf("Error opening file for writing.\n");
            return;
        }
        for (i = 0; i < tick_num; i++) {
            printf("Enter the seat number: --->");
            scanf("%d", &res_seat);
            printf("Enter the name of person:---> ");
            scanf("%s", res_name); // Removed &
            fprintf(f, "%d %d %s\n", bus_num, res_seat, res_name);
        }
        fclose(f); // Added file close
        printf("Press any key...");
        getchar();
        system("cls");
        seat_available[bus_num - 1] -= tick_num;
        printf("Congratulations!!! Your ticket has been booked successfully!!\n\n\n");
        printf("Details:\nBus No. ===> %d\nName \t===> %s\nSeat No.===> %d.\n", bus_num, res_name, res_seat);

        getchar();
    }
    getchar();
}

void check_available() {
    int i;
    printf("Bus Number \t   Available seats\n");
    for (i = 0; i < 4; i++) {
        printf("%d\t\t%d\n", i + 1, seat_available[i]);
    }
    printf("\n\n\n");
}

void ticket_cancel() {
    int bus_num, cancel_num;
    bus_list_preview();
    printf("Enter the bus number you want to cancel: ");
    scanf("%d", &bus_num);

    if (bus_num < 1 || bus_num > 4) {
        printf("Number invalid. Please choose between 1 to 4\n");
        return;
    }
    printf("Enter the number of ticket you want to cancel: ");
    scanf("%d", &cancel_num);

    if (cancel_num > seat_available[bus_num - 1]) {
        printf("You cannot cancel more tickets than available.\n Available tickets: %d\n", seat_available[bus_num - 1]);
        return;
    }
    seat_available[bus_num - 1] += cancel_num;
    printf("Ticket cancellation successful. %d ticket(s) have been canceled from bus number %d.\n", cancel_num, bus_num);
}

void ticket_modify() {
    int bus_num, old_seat, new_seat;
    bus_list_preview();
    printf("Enter the bus number you want to modify..");
    scanf("%d", &bus_num);
    if (bus_num < 1 || bus_num > 4) {
        printf("Invalid number. Please choose number 1 to 4.\n");
        return;
    }
    printf("Enter your old seat number: ");
    scanf("%d", &old_seat);
    if (old_seat < 1 || old_seat > 30) {
                printf("Invalid seat number. Please recheck your seat number.\n");
        return;
    }
    printf("Now, enter a new seat number: ");
    scanf("%d", &new_seat);
    if (new_seat < 1 || new_seat > 30) {
        printf("Invalid seat number. Choose 1 to 30.\n");
        return;
    }
    printf("Modification successful.\n(Bus No. %d) ==> Seat No. %d changed to Seat No. %d.\n", bus_num, old_seat, new_seat);
}

void ticket_history() {
    FILE *f;
    int i;
    system("cls");
    printf("================================= TICKET BOOKING HISTORY =================================\n\n");

    f = fopen(FILE_NAME,"r");

    if (f == NULL){
        printf("No booking history available.\n");
    }else{
        int bus_num, seat_num;
        char name[MAX_LENGTH]; // Changed to array to store strings
        printf("Booking History.\n\n");
        printf("Bus No.\t\t  Seat No.\t\t Passenger Name.\n");
        while (fscanf(f,"%d %d %s",&bus_num, &seat_num, name) != EOF){
            printf("%d\t\t\t%d\t\t\t%s\n", bus_num, seat_num, name);
        }
        fclose(f);
    }
    printf("\n\n\nPress any key to return to main menu..\n");
    getchar();
    getchar();
}

void close() {
    system("cls");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t    Bye Bye!! \n\t\t\t\t\tThank you for using our program. \n\t\t\t\t\t\t  See you soon!\n");
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t/t\t\t     <Samman Raj Shrestha>");

}

void welcome() {
    printf("\n\n\n\n\n\n\n\n\n\n");
    printf("\t\t\t\t\t\t=============================================\n");
    printf("\t\t\t\t\t\t     Welcome to the Bus Reservation System\n");
    printf("\t\t\t\t\t\t=============================================\n\n\n");
    printf("\t\t\t\t\t\t\t  This project is made by\n");
    printf("\t\t\t\t\t\t\t    Samman Raj Shrestha\n\n\n");
    printf("\t\t\t\t\t\t=============================================\n\n\n\n\n");
    getchar();
}

