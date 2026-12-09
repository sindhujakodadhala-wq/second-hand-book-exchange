#include <stdio.h>
#include <string.h>

#define DAYS 30

struct Booking {
    int   booked;          /* 0 = free, 1 = booked */
    char  name[30];
    float total;
    float advance;
    float balance;
};

struct Booking hall[DAYS + 1];   /* index 1..30 = date */

void showBooked(void) {
    int any = 0;
    printf("\n--- Booked dates ---\n");
    for (int d = 1; d <= DAYS; d++)
        if (hall[d].booked) {
            printf("%2d  %-6s Adv %-6.0f Bal %.0f\n",
                   d, hall[d].name, hall[d].advance, hall[d].balance);
            any = 1;
        }
    if (!any) printf("No bookings.\n");
}

void bookHall(int date, const char *name, float total, float advance) {
    if (date < 1 || date > DAYS) { printf("\nInvalid date %d.\n", date); return; }
    if (hall[date].booked) {
        printf("\nDate %d already booked by %s.\nBooking refused.\n", date, hall[date].name);
        return;
    }
    hall[date].booked  = 1;
    strcpy(hall[date].name, name);
    hall[date].total   = total;
    hall[date].advance = advance;
    hall[date].balance = total - advance;
    printf("\nDate %d booked for %s. Advance Rs.%.0f paid, balance Rs.%.0f.\n",
           date, name, advance, hall[date].balance);
}

void payBalance(int date, float amount) {
    if (!hall[date].booked) { printf("\nNo booking on date %d.\n", date); return; }
    if (amount > hall[date].balance) amount = hall[date].balance;
    hall[date].balance -= amount;
    printf("\nDate %d: received Rs.%.0f, balance left Rs.%.0f.\n", date, amount, hall[date].balance);
}

/* Refund rule: 15+ days before = 100% of advance, 7-14 days = 50%, less than 7 days = 0 */
void cancelBooking(int date, int today) {
    if (!hall[date].booked) { printf("\nNo booking on date %d.\n", date); return; }
    int daysLeft = date - today;
    int percent  = (daysLeft >= 15) ? 100 : (daysLeft >= 7) ? 50 : 0;
    float refund = hall[date].advance * percent / 100;
    printf("\nDate %d cancelled (%d days before).\nRefund %d%% = Rs.%.0f\n",
           date, daysLeft, percent, refund);
    hall[date].booked = 0;
}

void freeDates(void) {
    printf("\n--- Free dates ---\n");
    for (int d = 1; d <= DAYS; d++)
        if (!hall[d].booked) printf("%d ", d);
    printf("\n");
}

int main(void) {
    bookHall(5,  "Ravi",  50000, 15000);
    bookHall(12, "Anita", 60000, 20000);
    bookHall(20, "Kiran", 45000, 10000);
    bookHall(12, "Suresh", 40000, 10000);   /* double booking */
    payBalance(5, 35000);
    showBooked();
    cancelBooking(20, 1);                   /* 19 days before */
    cancelBooking(12, 8);                   /* 4 days before  */
    freeDates();
    return 0;
}
