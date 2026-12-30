#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RESERVATIONS 100

/* ====== STRUCTURES ====== */

typedef struct {
	char reservationId[50];
	char checkInDate[50]; // MM-DD-YY
	char roomType[50];
	int daysStay;
	int roomNumber;
	char customerName[50];
	char phoneNumber[12];
	char discountType[50]; 
	float subtotal;
	float discountAmt;
	float totalDue;
} Reservation;

// Create an array of structures and count of reservations
Reservation reservations[MAX_RESERVATIONS];
int reservationCount = 0;
int nextReservationId = 1;

/* ====== FORWARD DECLARATIONS ====== */

// CRUD FUNCTIONS
void addReservation();
void searchReservation();
void updateReservation(int reservationIndex);
void deleteReservation(int reservationIndex);
void displayReservations();

// OTHER FUNCTIONS
void seedReservations();

int main() {
	
	// SEEDS SAMPLE RESERVATIONS
	seedReservations();
	
	int choice;
	
	do {
		
		printf("\n||=== HOTEL RESERVATION MANAGER ===||\n");
		printf("[1] Add Reservation\n");
		printf("[2] Search / Manage Reservation\n");
		printf("[3] Display Reservations\n");
		printf("[4] Exit Program\n");
		printf("Please enter your choice: ");
		
		if (scanf("%d", &choice) != 1 || choice > 4 || choice < 1) {
			printf("Invalid Input: Please Enter a valid integer.\n");
			while (getchar() != '\n'); 
			choice = 0;
			continue;
		}
		
		switch(choice){
			case 1: {
				printf("\n|| === Add Reservation ===||\n");
				addReservation();
				break;
			}
			case 2: {
				printf("\n||=== Search Reservation ===||\n");
				searchReservation();
				break;
			}
			case 3: {
				printf("\n||=== Display Reservations ===||\n");
				displayReservations();
				break;
			}
			case 4: {
				printf("\nExiting Program...\n");
				break;
			}
		}
		
	} while(choice != 4);
	
	return 0;
}

/* === CRUD FUNCTIONS === */
void addReservation() {
	
	int roomChoice = 0;
	int hasDiscount = 0;
	int discountChoice = 0;
	float roomRate = 0.0f;
	
	if (reservationCount >= MAX_RESERVATIONS) {
		printf("Storage full: cannot hold more reservations in memory.\n");
		return;
	}

	Reservation r = {0};

	// 1. Generate reservation ID
	// TODO: pede to mapalitan depende sa hash table, kung ano mas convenient sainyo.
	snprintf(r.reservationId, sizeof(r.reservationId), "RES-%03d", nextReservationId++);

	// 2. Ask for check-in date
	do {
		int mm = 0, dd = 0, yy = 0;
		int validDate = 0;

		printf("Check-in Date (MM-DD-YY): ");
		if (scanf("%49s", r.checkInDate) == 1 && strlen(r.checkInDate) == 8) {
			if (sscanf(r.checkInDate, "%2d-%2d-%2d", &mm, &dd, &yy) == 3 &&
				r.checkInDate[2] == '-' && r.checkInDate[5] == '-' &&
				mm >= 1 && mm <= 12 && dd >= 1 && dd <= 31 && yy >= 0 && yy <= 99) {

				validDate = 1;

			}
		}
		while (getchar() != '\n');

		if (!validDate) {
			printf("Invalid Input: Use valid MM-DD-YY format (e.g., 01-10-27).\n");
			r.checkInDate[0] = '\0';
		}
	} while (strlen(r.checkInDate) == 0);

	// 3. Ask for room type with prices
	do {
		printf("\nSelect Room Type:\n");
		printf("[1] Standard - PHP 2,500.00 / night\n");
		printf("[2] Deluxe   - PHP 2,500.00 / night\n");
		printf("[3] Suite    - PHP 4,000.00 / night\n");
		printf("Enter Choice: ");

		if (scanf("%d", &roomChoice) != 1 || roomChoice < 1 || roomChoice > 3) {
			printf("Invalid Input: Please enter 1, 2, or 3.\n");
			while (getchar() != '\n');
			roomChoice = 0;
		}
	} while (roomChoice < 1 || roomChoice > 3);

	if (roomChoice == 1) {
		strcpy(r.roomType, "Standard");
		roomRate = 2500.0f;
	} else if (roomChoice == 2) {
		strcpy(r.roomType, "Deluxe");
		roomRate = 2500.0f;
	} else {
		strcpy(r.roomType, "Suite");
		roomRate = 4000.0f;
	}

	// 4. Ask for days stay
	do {
		printf("Days Stay: ");
		if (scanf("%d", &r.daysStay) != 1 || r.daysStay <= 0) {
			printf("Invalid Input: Please enter a positive number of days.\n");
			while (getchar() != '\n');
			r.daysStay = 0;
		}
	} while (r.daysStay <= 0);

	// 5. Check for available rooms
	
	// TODO: bali parang validation dito need.
	//       (1) based on room type check mo isang room kung occupied ba sya sa date-range na i rereserve. for example if 5 days reservation and so sample i ccheck mo from feb 5-10 kung occupied ba. if yes then check mo next room until ma check mo lahat
	
	for (int i = 0; i < reservationCount; i++) {

		cnt = 0
		int cmm = 0, cdd = 0, cyy = 0, mm = 0, dd = 0, yy = 0;
		
		sscanf(reservations[i].checkInDate, "%2d-%2d-%2d", &cmm, &cdd, &cyy);
		sscanf(r.checkInDate, "%2d-%2d-%2d", &mm, &dd, &yy);

		/* (2) if may room na hindi occupied at the given date-range, 
		 * set mo ung room na un as roomNumber ng reservation. 
		 * if all occupied then ask mo if gusto nila i QUEUE sila for that day
		 * in case na ma free up or return to menu if ayaw na
		*/

	}


	// 6. Ask for customer name
	do {
		printf("Customer Name: ");
		if (scanf(" %49[^\n]", r.customerName) != 1 || strlen(r.customerName) == 0) {
			printf("Invalid Input: Please enter a customer name.\n");
			while (getchar() != '\n');
			r.customerName[0] = '\0';
		}
	} while (strlen(r.customerName) == 0);

	// 7. Ask for phone number
	do {
		int validPhone = 1;
		printf("Phone Number (11 digits): ");
		if (scanf("%11s", r.phoneNumber) != 1 || strlen(r.phoneNumber) != 11) {
			validPhone = 0;
		} else {
			for (int i = 0; i < 11; i++) {
				if (r.phoneNumber[i] < '0' || r.phoneNumber[i] > '9') {
					validPhone = 0;
					break;
				}
			}
		}
		while (getchar() != '\n');

		if (!validPhone) {
			printf("Invalid Input: Please enter an 11-digit phone number.\n");
			r.phoneNumber[0] = '\0';
		}
	} while (strlen(r.phoneNumber) != 11);

	// 8 & 9. Discount eligibility and type
	do {
		printf("\nAre you eligible for a discount?\n");
		printf("[1] Yes (20%% off)\n");
		printf("[2] No\n");
		printf("Enter Choice: ");
		
		if (scanf("%d", &hasDiscount) != 1 || (hasDiscount != 1 && hasDiscount != 2)) {
			printf("Invalid input. Enter 1 for Yes or 2 for No.\n");
			while (getchar() != '\n');
			hasDiscount = 0;
		}
	} while (hasDiscount != 1 && hasDiscount != 2);

	if (hasDiscount == 2) {
		strcpy(r.discountType, "None");
	} else {
		do {
			printf("\nSelect Discount Type:\n");
			printf("[1] PWD (20%% off)\n");
			printf("[2] Senior (20%% off)\n");
			printf("Enter Discount Type: ");
			
			if (scanf("%d", &discountChoice) != 1 || (discountChoice != 1 && discountChoice != 2)) {
				printf("Invalid input. Enter 1 for PWD or 2 for Senior.\n");
				while (getchar() != '\n');
				discountChoice = 0;
			}
		} while (discountChoice != 1 && discountChoice != 2);

		if (discountChoice == 1) {
			strcpy(r.discountType, "PWD");
		} else {
			strcpy(r.discountType, "Senior");
		}
	}

	// 10. Computation 
	
	r.subtotal = roomRate * r.daysStay;
	if (hasDiscount == 1) {
		r.discountAmt = r.subtotal * 0.20f;
	} else {
		r.discountAmt = 0.0f;
	}
	r.totalDue = r.subtotal - r.discountAmt;

	// TODO: insert sa hash index dito, basically i cconnect mo ung data sa hash table. ket lakihan nyo na capacity ng hash table para mas maiwasan collision hassle dagdag linked list pa para ma resolve.
	
	reservations[reservationCount++] = r;
	printf("Reservation added (ID: %s).\n", r.reservationId);
}

void searchReservation() {
	// TODO: create merge sort function and binary search algorithms, this satisfies the algorithm part
	
	// bali mangyayari dito is gagamit ng hash table for fast lookups instead of array searching
	// if tama pagkakaintindi ko dapat ang laman ng hash table is ung key(reservationId) and ung index ng reservationId na yon, parang kunwari (RES-004, 3) meaning ung data ng RES-004 ay nasa index 3 ng reservations array

	int foundIndex = -1; // Placeholder hanggat di pa nagagawa ung block para sa index

	if (foundIndex < 0 || foundIndex >= reservationCount) {
		printf("No matching reservation selected/found.\n");
		return;
	}

	int action = 0;
	do {
		printf("\nReservation found: %s (%s)\n",
			reservations[foundIndex].reservationId,
			reservations[foundIndex].customerName);
		printf("[1] Update Reservation\n");
		printf("[2] Delete Reservation\n");
		printf("[3] Return to Menu\n");
		printf("Enter Choice: ");

		if (scanf("%d", &action) != 1 || action < 1 || action > 3) {
			printf("Invalid Input: Enter 1, 2, or 3.\n");
			while (getchar() != '\n');
			action = 0;
		}
	} while (action < 1 || action > 3);

	switch (action) {
		case 1:
			updateReservation(foundIndex);
			break;
		case 2:
			deleteReservation(foundIndex);
			break;
		case 3:
			break;
	}
}

void updateReservation (int reservationIndex) {
	// TODO: (Dependent on SearchReservation) pwede nyo itanong sa user if anong part usto nila i update menu-style then switch case nalang kaso based on selection nila.
	//        Since hash tables ay magiging based sa reservationId i dont think na may magbabago sa hashtables upon updating info.
}

void deleteReservation (int reservationIndex) {
	// TODO: (Dependent on SearchReservation) well basically delete, though mag mmatter din ata to sa hash tables so yeah kayo na dito.
}

void displayReservations() {
	if (reservationCount == 0) {
		printf("No reservations found.\n");
		return;
	}

	for (int i = 0; i < reservationCount; i++) {
		Reservation r = reservations[i];
		printf("[%d] %s | Room %d (%s) | %s | %s | %s | %d days | %s | Total: %.2f\n",
			i + 1,
			r.reservationId,
			r.roomNumber,
			r.roomType,
			r.customerName,
			r.phoneNumber,
			r.checkInDate,
			r.daysStay,
			r.discountType,
			r.totalDue
		);
	}
}

/* === SEED SAMPLE VALUES (FOR TESTING) === */
void seedReservations() {
	
	// TODO: also seed nyo dito ung hash table entries para sa sa mga samples pag nagawa nyo na ung data struct.
	
	if (reservationCount > 0) {
		return;
	}

	Reservation sample[3] = {
		{"RES-001", "01-10-27", "Deluxe",   2, 101, "Juan Dela Cruz", "09171234567", "None",   5000.0f,    0.0f, 5000.0f},
		{"RES-002", "01-12-27", "Suite",    3, 204, "Maria Santos",   "09189876543", "Senior", 12000.0f, 2400.0f, 9600.0f},
		{"RES-003", "01-15-27", "Standard", 1, 105, "Pedro Reyes",    "09195551234", "PWD",    2500.0f,  500.0f, 2000.0f}
	};

	for (int i = 0; i < 3 && reservationCount < MAX_RESERVATIONS; i++) {
		reservations[reservationCount++] = sample[i];
	}

	nextReservationId = reservationCount + 1;
}

// add nyo nalang ung other functions na need nyo after (ex: ung enqueue, dequeue, check ng queue na data structure) 
// wag nyo lang kalimutan na i comment ung /* === Category === */ para malinis ung pagkaka segregate ng functions pag binasa.
