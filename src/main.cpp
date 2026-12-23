/*
 * main.cpp
 *
 *  Created on: Dec 10, 2026
 *      Author: Alyssa MacDonald
 *      Purpose: Main menu that displays the Corner Grocer Tracker and main functions for choice options
 */

#include "ItemTracker.h"
#include <iostream>
#include <string>
#include <cctype>

/*
 * Displays the main menu screen and menu option for the Corner Grocer program.
 * Parameters: None
 * Return: None
 */
void printMainMenu() {
	std::cout << "==========================================" << std::endl;
	std::cout << "       Corner Grocer Item Tracker" << std::endl;
	std::cout << "1. Search an item's purchase frequency" << std::endl;
	std::cout << "2. Display all items and purchase frequencies" << std::endl;
	std::cout << "3. Display item purchase histogram" << std::endl;
	std::cout << "4. Exit program" << std::endl;
	std::cout << "==========================================" << std::endl;
	std::cout << "Enter your choice (1-4): " << std::endl;
}

/*
 * Formats the user input item names so that the first letter of the item is uppercase and the remaining letters remain lowercase.
 * This ensures the user-input items stay consistent with the file's capitalization style ("kale" -> "Kale").
 * Parameters:
 * std::string itemNotCapitalized - the non-capitalized item name from the user
 * Return:
 * std::string - Creates the properly capitalized item for list
 */
std::string itemCapitalized(std::string itemNotCapitalized) {
	if (!itemNotCapitalized.empty()) {
		itemNotCapitalized[0] = std::toupper(itemNotCapitalized[0]);
		for (unsigned int i = 1; i < itemNotCapitalized.length(); ++i) {
			itemNotCapitalized[i] = std::tolower(itemNotCapitalized[i]);
		}
	}

	return itemNotCapitalized;
}

/*
 * Main looping system and functions for ItemTracker menu choices.
 * Parameters: None
 * Return:
 * int - Returns 0 when the program exits successfully
 */
int main() {
	ItemTracker groceryListTracker("CS210_Project_Three_Input_File.txt", "frequency.dat");

	int mainMenuSelection = 0;
	std::string itemToGrab;

	while (mainMenuSelection != 4) {

		printMainMenu();

		if (!(std::cin >> mainMenuSelection)) {
			std::cout << "Invalid entry: Please enter a number from 1 to 4." << std::endl;
			std::cin.clear();
			std::cin.ignore(1000, '\n');
			continue;
		}

		switch (mainMenuSelection) {
		case 1: {
			std::cout << "Enter the item to be searched: " << std::endl;
			std::cin >> itemToGrab;
			itemToGrab = itemCapitalized(itemToGrab);

			int countItem = groceryListTracker.retrieveFrequencyItem(itemToGrab);
			std::cout << itemToGrab << " was purchased " << countItem << " time(s)." << std::endl;
			break;
		}
		case 2: {
			groceryListTracker.printFrequencyAllItems();
			break;
		}
		case 3: {
			groceryListTracker.printHistogram();
			break;
		}
		case 4: {
			std::cout << "Exiting program: Thank you for using Corner Grocer Item Tracker, goodbye!" << std::endl;
			break;
		}
		default: {
			std::cout << "Invalid entry: Please select an option from 1 to 4." << std::endl;
			break;
		}
		}
	}
	return 0;
}
