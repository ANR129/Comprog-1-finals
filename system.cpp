#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>
#include <sstream>
#include <map>
using namespace std;

// Prototypes
void navigation();
void customerRecords();
void reservationRecords();
void billOut();

void createCustomer();
void updateCustomer();
void viewCustomer();

void createOrder();
void processOrder(map<string, pair<double, int>> &menu, const string &category, ofstream &ordersFile);
void viewOrders();

// Main
int main() {
	char choice;
	do {
		navigation();
		cout << "Choose: ";
		cin >> choice;
		choice = toupper(choice);

		switch (choice) {
		case 'A':
			customerRecords();
			break;
		case 'B':
			reservationRecords();
			break;
		case 'C':
			billOut();
			break;
		case 'X':
			cout << "Exiting System.\n";
			break;
		default:
			cout << "Invalid choice.\n";
		}
	} while (choice != 'X');
	return 0;
}

// Navigation Menu
void navigation() {
	cout << "-MAIN MENU-\n";
	cout << "[A] Create Customer Record\n";
	cout << "[B] Create Reservation Record\n";
	cout << "[C] Bill Out Module\n";
	cout << "[X] Exit\n";
}

// Customer Record
void customerRecords() {
	char choice;
	do {
		cout << "-CUSTOMER RECORD MODULE-\n";
		cout << "[A] Create Customer Record\n";
		cout << "[B] Update Customer Record\n";
		cout << "[C] View Customer Record\n";
		cout << "[X] Return to Main Menu\n";
		cin >> choice;

		switch (toupper(choice)) {
		case 'A':
			createCustomer();
			break;
		case 'B':
			updateCustomer();
			break;
		case 'C':
			viewCustomer();
			break;
		case 'X':
			cout << "Returning to Main Menu.\n";
			break;
		default:
			cout << "Invalid choice.\n";
		}
	} while (toupper(choice) != 'X');
}

// Create Customer Record
void createCustomer() {
	ofstream customerFile("Customer_Records.txt", ios::app);
	if (!customerFile) {
		cerr << "Cannot open file.\n";
		return;
	}

	string name, contact, date, time;
	int guests;

	cout << "\nEnter Customer Name: ";
	cin.ignore();
	getline(cin, name);
	cout << "Enter Contact Number: ";
	getline(cin, contact);
	cout << "Enter Reservation Date (Year-Month-Day): ";
	getline(cin, date);
	cout << "Enter Reservation Time (Hour:Minute AM/PM): ";
	getline(cin, time);
	cout << "Enter Number of Guests: ";
	cin >> guests;

	customerFile << name << "|" << contact << "|" << date << "|" << time << "|" << guests << "\n";
	customerFile.close();
	cout << "Customer record saved.\n";
}

// Update Customer Record
void updateCustomer() {
	ifstream customerFile("Customer_Records.txt");
	if (!customerFile) {
		cerr << "Cannot open or find file.\n";
		return;
	}

	vector<string> records;
	string line, searchName, updatedRecord;
	bool found = false;

	cout << "\nEnter the name of the customer to update: ";
	cin.ignore();
	getline(cin, searchName);


	while (getline(customerFile, line)) {
		stringstream ss(line);
		string name;
		getline(ss, name, '|');

		if (name == searchName) {
			found = true;

			// Prompt for updated details
			string contactNo, date, time;
			int guests;

			cout << "Enter new Contact Number: ";
			getline(cin, contactNo);
			cout << "Enter new Reservation Date (Year-Month-Day): ";
			getline(cin, date);
			cout << "Enter new Reservation Time (Hour:Minute AM:PM): ";
			getline(cin, time);
			cout << "Enter new Number of Guests: ";
			cin >> guests;

			updatedRecord = name + "|" + contactNo + "|" + date + "|" + time + "|" + to_string(guests);
			records.push_back(updatedRecord);
		} else {
			records.push_back(line);
		}
	}
	customerFile.close();

	if (!found) {
		cout << "Customer not found.\n";
		return;
	}

	ofstream outFile("Customer_Records.txt");
	if (!outFile) {
		cerr << "Error updating file.\n";
		return;
	}
	for (const string& record : records) {
		outFile << record << "\n";
	}
	outFile.close();
	cout << "Customer record updated successfully.\n";
}

// View Customer Record
void viewCustomer() {
	ifstream customerFile("Customer_Records.txt");
    if (!customerFile) {
        cerr << "Cannot open or find the file.\n";
        return;
    }

    cout << "\n-CUSTOMER RECORDS-\n";
    cout << left << setw(20) << "Name" 
         << setw(15) << "Contact" 
         << setw(15) << "Date" 
         << setw(10) << "Time" 
         << setw(10) << "Guests" << "\n";
    cout << "---------------------------------------------------------------\n";

    string line;
    bool recordsFound = false;
    while (getline(customerFile, line)) {
        stringstream ss(line);
        string name, contact, date, time, guests;
        getline(ss, name, '|');
        getline(ss, contact, '|');
        getline(ss, date, '|');
        getline(ss, time, '|');
        getline(ss, guests, '|');

        cout << left << setw(20) << name 
             << setw(15) << contact 
             << setw(15) << date 
             << setw(10) << time 
             << setw(10) << guests << "\n";

        recordsFound = true;
    }

    if (!recordsFound) {
        cout << "No customer records found.\n";
    }

    customerFile.close();
}

// Reservation Record
void reservationRecords() {
	char choice;
	do {
		cout << "-RESERVATION RECORD MODULE-\n";
		cout << "[A] Create Orders Record\n";
		cout << "[B] View Orders Record\n";
		cout << "[X] Return to Main Menu\n";
		cin >> choice;

		switch (toupper(choice)) {
		case 'A':
			createOrder();
			break;
		case 'B':
			viewOrders();
			break;
		case 'X':
			cout << "Returning to Main Menu.\n";
			break;
		default:
			cout << "Invalid choice.\n";
		}
	} while (toupper(choice) != 'X');
}

// Create Order Record
void createOrder() {
	char menuChoice;
	bool done = false;
	ofstream ordersFile("Orders_Records.txt", ios::app); 

	if (!ordersFile) {
		cerr << "Cannot open file.\n";
		return;
	}

	map<string, pair<double, int>> mealsMenu = {
		{"Burger", {120.50, 0}},
		{"Pasta", {150.75, 0}},
		{"Pizza", {300.00, 0}},
		{"Salad", {80.25, 0}},
		{"Steak", {500.00, 0}}
	};

	map<string, pair<double, int>> drinksMenu = {
		{"Water", {20.00, 0}},
		{"Soda", {50.00, 0}},
		{"Juice", {70.50, 0}},
		{"Coffee", {60.00, 0}},
		{"Tea", {45.00, 0}}
	};

	map<string, pair<double, int>> dessertsMenu = {
		{"Ice Cream", {100.00, 0}},
		{"Cake", {150.00, 0}},
		{"Pie", {120.00, 0}},
		{"Pudding", {90.00, 0}},
		{"Cookies", {75.00, 0}}
	};

	map<string, pair<double, int>> sideDishesMenu = {
		{"Fries", {50.00, 0}},
		{"Onion Rings", {65.00, 0}},
		{"Garlic Bread", {40.00, 0}},
		{"Coleslaw", {35.00, 0}},
		{"Chips", {30.00, 0}}
	};

	map<string, pair<double, int>> bundledMenu = {
		{"Combo 1", {200.00, 0}},
		{"Combo 2", {250.00, 0}},
		{"Combo 3", {300.00, 0}},
		{"Combo 4", {350.00, 0}},
		{"Combo 5", {400.00, 0}}
	};

	while (!done) {
		cout << "-ORDER MENU-\n";
		cout << "[A] Meals Menu\n";
		cout << "[B] Drinks Menu\n";
		cout << "[C] Desserts Menu\n";
		cout << "[D] Side Dishes Menu\n";
		cout << "[E] Bundled Menu\n";
		cout << "[X] Return to Reservation Menu\n";
		cin >> menuChoice;

		switch (toupper(menuChoice)) {
		case 'A':
			cout << "-MEALS MENU-:\n";
			processOrder(mealsMenu, "Meals", ordersFile);
			break;
		case 'B':
			cout << "-DRINKS MENU-:\n";
			processOrder(drinksMenu, "Drinks", ordersFile);
			break;
		case 'C':
			cout << "-DESSERTS MENU-:\n";
			processOrder(dessertsMenu, "Desserts", ordersFile);
			break;
		case 'D':
			cout << "-SIDE DISHES MENU-:\n";
			processOrder(sideDishesMenu, "Side Dishes", ordersFile);
			break;
		case 'E':
			cout << "-BUNDLED MENU-:\n";
			processOrder(bundledMenu, "Bundled", ordersFile);
			break;
		case 'X':
			done = true;
			break;
		default:
			cout << "Invalid choice.\n";
		}
	}

	ordersFile.close();
}

// Process Order
void processOrder(map<string, pair<double, int>> &menu, const string &category, ofstream &ordersFile) {
	int quantity;
	double totalCost = 0.0;

	do {
		cout << "\nAvailable items:\n";
		for (const auto &item : menu) {
			cout << "- " << item.first << " (PHP " << fixed << setprecision(2) << item.second.first << ")\n";
		}

		cout << "Choose an item or type X to return to Main Menu: ";
		cin.ignore();
		string itemName;
		getline(cin, itemName);

		if (itemName == "X" || itemName == "x") {
			break;
		}

		if (menu.find(itemName) != menu.end()) {
			cout << "Enter quantity for " << itemName << ": ";
			cin >> quantity;
			menu[itemName].second += quantity;
			double cost = menu[itemName].first * quantity;
			totalCost += cost;

			ordersFile << category << "|" << itemName << "|" << quantity << "|" << cost << "\n";

			cout << quantity << " " << itemName << "(s) added to your order. Subtotal: PHP "
			     << fixed << setprecision(2) << cost << "\n";
		} else {
			cout << "Invalid item.\n";
		}

	} while (true);

	cout << "\nOrder completed.\n";
}

// View Orders Record
void viewOrders() {
	ifstream ordersFile("Orders_Records.txt");
	if (!ordersFile) {
		cerr << "Cannot open or find the file.\n";
		return;
	}

	cout << "\n-ORDER RECORDS-\n";
	string line;
	double totalCost = 0.0;
	cout << left << setw(15) << "Category" << setw(20) << "Item Name"
	     << setw(10) << "Quantity" << setw(10) << "Subtotal (PHP)" << "\n";
	cout << "---------------------------------------------------------------\n";

	while (getline(ordersFile, line)) {
		stringstream ss(line);
		string category, itemName, quantityStr, subtotalStr;
		getline(ss, category, '|');
		getline(ss, itemName, '|');
		getline(ss, quantityStr, '|');
		getline(ss, subtotalStr, '|');

		double subtotal = stod(subtotalStr);
		totalCost += subtotal;

		cout << left << setw(15) << category
		     << setw(20) << itemName
		     << setw(10) << quantityStr
		     << setw(10) << fixed << setprecision(2) << subtotal << "\n";
	}
	cout << "---------------------------------------------------------------\n";
	cout << "Total Orders Cost: PHP " << fixed << setprecision(2) << totalCost << "\n";

	ordersFile.close();
}

// Bill Out Module
void billOut() {
    ifstream ordersFile("Orders_Records.txt");
    if (!ordersFile) {
        cerr << "Cannot open or find the file.\n";
        return;
    }

    cout << "\n-BILL OUT-\n";

    cout << "Enter Customer Name: ";
    cin.ignore(); 
    string customerName;
    getline(cin, customerName);

    ifstream customerFile("Customer_Records.txt");
    if (!customerFile) {
        cerr << "Cannot open or find customer records.\n";
        return;
    }

    string line;
    bool customerFound = false;
    while (getline(customerFile, line)) {
        stringstream ss(line);
        string name, contact, date, time, guests;
        getline(ss, name, '|');
        getline(ss, contact, '|');
        getline(ss, date, '|');
        getline(ss, time, '|');
        getline(ss, guests, '|');

        if (name == customerName) {
            cout << "\n-CUSTOMER INFORMATION-\n";
            cout << "Name: " << name << "\n";
            cout << "Contact: " << contact << "\n";
            cout << "Reservation Date: " << date << "\n";
            cout << "Reservation Time: " << time << "\n";
            cout << "Number of Guests: " << guests << "\n";
            customerFound = true;
            break;
        }
    }
    customerFile.close();

    if (!customerFound) {
        cout << "Customer record not found.\n";
        return;
    }

    cout << "\n-ORDER RECORDS-\n";
    cout << left << setw(20) << "Item Name" << setw(10) << "Quantity" << setw(10) << "Subtotal (PHP)" << "\n";
    cout << "---------------------------------------------\n";

    double totalCost = 0.0;
    while (getline(ordersFile, line)) {
        stringstream ss(line);
        string category, itemName, quantityStr, subtotalStr;
        getline(ss, category, '|');
        getline(ss, itemName, '|');
        getline(ss, quantityStr, '|');
        getline(ss, subtotalStr, '|');

        double subtotal = stod(subtotalStr);
        totalCost += subtotal;

        cout << left << setw(20) << itemName 
             << setw(10) << quantityStr 
             << setw(10) << fixed << setprecision(2) << subtotal << "\n";
    }
    cout << "---------------------------------------------\n";
    cout << "Total Bill Amount: PHP " << fixed << setprecision(2) << totalCost << "\n";
    ordersFile.close();


    double payment;
    cout << "\nEnter Payment Amount: PHP ";
    cin >> payment;

    if (payment >= totalCost) {
        double change = payment - totalCost;
        cout << "Payment Accepted. Change: PHP " << fixed << setprecision(2) << change << "\n";
    } else {
        double shortfall = totalCost - payment;
        cout << "Insufficient Payment. Shortfall: PHP " << fixed << setprecision(2) << shortfall << "\n";
    }


    ofstream clearFile("Orders_Records.txt", ios::trunc);
    if (!clearFile) {
        cerr << "Error clearing the file.\n";
    } else {
        cout << "\nOrders have been billed out and records cleared.\n";
    }
    clearFile.close();
}