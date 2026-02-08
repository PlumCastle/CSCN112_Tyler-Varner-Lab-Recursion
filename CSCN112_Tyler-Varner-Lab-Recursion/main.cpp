// Name: Tyler Varner
// Date: 2026-02-08
// Class: CSCN112
// Description: This is a C++ program that uses recursion to
//				calculate and summarize costs associated with
//				Health Care Options (HCO) assets.

// Preprocessor directives
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>

// Declare namespace
using namespace std;

// Define colors
#define RESET "\033[0m"
#define GRAY  "\033[90m"

// Declare global constants
const int    F_WIDTH{ 80 },
             H_WIDTH{ 40 },
             Q_WIDTH{ 20 },
             I_WIDTH{ 8 };
const string INDENT{ string(I_WIDTH, ' ') };

// Declare enumeration for menu options
enum MenuOptions { INPUTS = 1, PRINT_SCREEN, PRINT_FILE, EXIT };

// Function definition: Convert a number to a string accurate to 2 decimal places
string dtos(double input) {
	// Declare variables
	ostringstream output;

	// Set precision, convert to string, and return the output
	output << fixed << setprecision(2) << input;
	return output.str();
}

// Function definition: Clear the input buffer
void clearBuff() {
	// Escape a potential fail state and clear buffer
	if (cin.rdbuf()->in_avail() > 0) {
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

// Function definition: Wait for user
void wait() {
	// Declare variables
	char input;

	// Clear the buffer and prompt the user to continue
	clearBuff();
	cout << endl << INDENT << "Press the Enter key to continue . . . ";
	cin.get(input);
}

// Function definition: Get a string input from the user
void getStr(string& input, string prompt) {
	// Clear the buffer and prompt the user for input
	clearBuff();
	cout << INDENT << prompt;
	getline(cin, input);
}

// Function definition: Get a valid integer input from the user
template<typename T>
T getNum(T& input, string prompt) {
	// Ensure valid numeric input
	do {
		// Clear the buffer and prompt the user
		clearBuff();
		cout << INDENT << prompt;
		cin >> input;

		// Check for failures
		if (!cin) {
			// Invalid type: Notify the user
			cout << INDENT << "ERROR: Invalid input. Please enter a number." << endl;
		}
		else if (input < 0) {
			// Negative value: Notify the user
			cout << INDENT << "ERROR: Negative input. Please retry." << endl;
		}
		else {
			// Valid input: Return the value
			return input;
		}
	} while (!cin || input < 0);
}

// Function definition: Construct a text block (header / footer)
string textBlock(const vector<string>& title) {
	// Declare variables
	string text_out = "";
	int    text_buffer = 0;

	// Construct a formatted block with centered text using iteration
	text_out += string(F_WIDTH, '*') + '\n';
	for (const auto& line : title) {
		// Format each line using a text buffer to center the text
		text_buffer = (F_WIDTH - 2 - line.length()) / 2;
		text_out += "*" + string(text_buffer, ' ') + line + string(text_buffer + line.length() % 2, ' ') + "*\n";
	}
	text_out += string(F_WIDTH, '*') + '\n';

	// Return the formatted block
	return text_out;
}

// Function definition: Recursive depreciation calculation
string depreciate(double asset_book, double& asset_salvage, int& asset_life, int period, double depreciation_total) {
	// Declare variables
	ostringstream output;

	// End case: Display the total depreciation
	if (period > asset_life) {
		output << endl << endl << setw(I_WIDTH + Q_WIDTH) << left << "Total Depreciation:" << setw(Q_WIDTH) << right << dtos(depreciation_total) << endl;
	}
	else {
		// Recursive case: Calculate depreciation
		double depreciation = ((1.0 / asset_life) * 2) * asset_book;
		double asset_salvage_updated = asset_book - depreciation;
		if (asset_salvage_updated < asset_salvage || period == asset_life) { depreciation = asset_book - asset_salvage; } // Ensure that the depreciation does not go below salvage value or equals it on the last period

		// Print the period, depreciation expense, and book value
		output << endl << INDENT << setw(Q_WIDTH) << left << period << setw(Q_WIDTH) << right << dtos(depreciation) << setw(Q_WIDTH) << right << dtos(asset_book - depreciation);
		output << depreciate(asset_book - depreciation, asset_salvage, asset_life, period + 1, depreciation_total + depreciation); // Continue recursion
	}

	// Return output as a string
	return output.str();
}

// Function definition: Display an option menu
int menuOption(bool& asset_defined) {
	// Declare variables
	int input = 0;

	// Clear the screen and display header
	system("cls");
	cout << textBlock(vector<string>{ "Health Care Options, Inc.", "Depreciation Calculator" });

	// Display menu options (fade out the print options if the asset is not defined)
	cout << endl << INDENT << "1. Enter inputs";
	cout << endl << (asset_defined ? RESET : GRAY) << INDENT << "2. Print depreciation schedule to screen" << RESET;
	cout << endl << (asset_defined ? RESET : GRAY) << INDENT << "3. Print depreciation schedule to file" << RESET;
	cout << endl << INDENT << "4. Exit" << endl << endl;

	// Get and validate user selection
	getNum(input, "Enter selection (number only): ");
	while (input < 1 || input > 4 || ((input == 2 || input == 3) && !asset_defined)) {
		if ((input == 2 || input == 3) && !asset_defined) {
			// Warn the user if they select a print option before defining the asset
			cout << INDENT << "ERROR: Asset information not defined. Please enter inputs first." << endl;
		}
		else {
			// Warn the user if the value is out of range
			cout << INDENT << "ERROR: Input not between 1 and 4. Please retry." << endl;
		}

		// Re-attempt input
		getNum(input, "Enter selection (number only): ");
	}
	cout << endl; // Extra line after input

	// Return valid user selection
	return input;
}

// Function definition: Display an asset information menu
void menuAssetInfo(string& asset_name, double& asset_cost, double& asset_salvage, int& asset_life) {
	// Clear the screen
	system("cls");

	// Display header
	cout << textBlock(vector<string>{ "Asset Information"}) << endl;

	// Get asset information
	getStr(asset_name, "Enter the name of the asset:           ");
	getNum(asset_cost, "Enter the asset's original cost ($):   ");
	getNum(asset_salvage, "Enter the asset's salvage value ($):   ");
	getNum(asset_life, "Enter the asset's useful life (years): ");
	cout << endl; // Extra line after input
}

// Function definition: Build the depreciation schedule
void buildReport(ostream& output, string& asset_name, double& asset_cost, double& asset_salvage, int& asset_life) {
	// Display header
	output << textBlock(vector<string>{"Health Care Options, Inc.", "Depreciation Schedule"});

	// Display asset information
	string INDENT_D = INDENT + INDENT;
	output << endl << setw(H_WIDTH) << left << INDENT_D + "Asset Name:" << setw(H_WIDTH) << right << asset_name + INDENT_D;
	output << endl << setw(H_WIDTH) << left << INDENT_D + "Original cost ($):" << setw(H_WIDTH) << right << dtos(asset_cost) + INDENT_D;
	output << endl << setw(H_WIDTH) << left << INDENT_D + "Salvage value ($):" << setw(H_WIDTH) << right << dtos(asset_salvage) + INDENT_D;
	output << endl << setw(H_WIDTH) << left << INDENT_D + "Useful life (years):" << setw(H_WIDTH) << right << to_string(asset_life) + INDENT_D << endl;

	// Display depreciation schedule
	output << endl << INDENT << setw(Q_WIDTH) << left << "Period" << setw(Q_WIDTH) << right << "Depreciation Expense ($)" << setw(Q_WIDTH) << right << "Book Value ($)";
	output << endl << INDENT << setw(H_WIDTH * 1.5) << dtos(asset_cost);
	output << depreciate(asset_cost, asset_salvage, asset_life, 1, 0); // 1 is the initial period, 0 is the total depreciation

	// Display footer
	output << endl << textBlock(vector<string>{"End of Report"});
}

// Function definition: Build the output printout
void buildPrint(string& asset_name, double& asset_cost, double& asset_salvage, int& asset_life) {
	// Clear the screen
	system("cls");

	// Print depreciation schedule to screen
	buildReport(cout, asset_name, asset_cost, asset_salvage, asset_life);

	// Wait for the user to continue
	wait();
}

// Function definition: Build the output file
void buildFile(string& asset_name, double& asset_cost, double& asset_salvage, int& asset_life) {
	// Clear the screen and display header
	system("cls");
	cout << textBlock(vector<string>{ "Health Care Options, Inc.", "Depreciation Schedule"}) << endl;

	// Declare variables
	string file_name = "";
	getStr(file_name, "Name the output file: ");
	ofstream file_out(file_name);

	// Export depreciation schedule to file
	buildReport(file_out, asset_name, asset_cost, asset_salvage, asset_life);
	file_out.close();

	// Notify the user that the file has been created
	cout << endl << INDENT << "Depreciation schedule has been exported to \"" << file_name << "\"" << endl;

	// Wait for the user to continue
	wait();
}

// Function definition: Display an exit message
int exit() {
	// Clear the screen, display the message, and pause the system
	system("cls");
	cout << textBlock(vector<string>{"Thank you for using the Depreciation Calculator system."}) << endl;
	system("pause");
	return 0;
}

// Main function
int main() {
	// Declare variables
	string asset_name = "";
	double asset_cost = 0,
		   asset_salvage = 0;
	int    asset_life = 0,
		   user_selection = 0;
	bool   asset_defined = false;

	// Main program loop
	do {
		// Display the option menu and get user selection
		user_selection = menuOption(asset_defined);

		// Display the appropriate sub-menu based on user selection
		switch (user_selection) {
		case INPUTS:
			// Get asset information from the user
			menuAssetInfo(asset_name, asset_cost, asset_salvage, asset_life);
			asset_defined = true; // Mark asset as defined
			break;
		case PRINT_SCREEN:
			// Print depreciation schedule to screen
			buildPrint(asset_name, asset_cost, asset_salvage, asset_life);
			break;
		case PRINT_FILE:
			// Print depreciation schedule to file
			buildFile(asset_name, asset_cost, asset_salvage, asset_life);
			break;
		case EXIT:
			// Exit depreciation calculator
			exit();
			break;
		}
	} while (user_selection != EXIT);

	// Return and exit
	return 0;
}