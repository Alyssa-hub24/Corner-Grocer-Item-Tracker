/*
 * ItemTracker.cpp
 *
 *  Created on: Dec 10, 2026
 *      Author: Alyssa MacDonald
 *      Purpose: Designs the class methods for ItemTracker and prints the histogram and frequencies of items
 */

#include "ItemTracker.h"
#include <iostream>
#include <fstream>
#include <iomanip>

/*
 * Builds an ItemTracker object, loads the data into the program, and creates a backup file.
 * Parameters:
 * const std::string& groceryInputFileName - The name of the file text reader
 * const std::string& groceryOutputFileName - The name of the main backup file that will be created
 * Return: None
 */
ItemTracker::ItemTracker(const std::string& groceryInputFileName, const std::string& groceryOutputFileName) {
	dataLoadFile(groceryInputFileName);
	backupFile(groceryOutputFileName);
}

/*
 * Reads the input file's contents and adds the grocery items to the groceryItemMap.
 * Parameters:
 * const std::string& groceryInputFileName - The name of the file text reader
 * Return: None
 */
void ItemTracker::dataLoadFile(const std::string& groceryInputFileName) {
	std::fstream mainInputFile(groceryInputFileName.c_str());
	std::string currGroceryItem;

	if (!mainInputFile.is_open()) {
		std::cerr << "Error: Input file " << groceryInputFileName << " was unable to open." << std::endl;
		return;
	}

	while (mainInputFile >> currGroceryItem) {
		groceryItemMap[currGroceryItem]++;
	}

	mainInputFile.close();
}


/*
 * Designs a written log of each item's frequency and ensures it is backed up in the output file.
 * Parameters:
 * const std::string& groceryOutputFileName - The name of the file for backup
 * Return: None
 */
void ItemTracker::backupFile(const std::string& groceryOutputFileName) const {
	std::ofstream mainOutputFile(groceryOutputFileName.c_str());

	if (!mainOutputFile.is_open()) {
		std::cerr << "Error: Unable to create the backup file " << groceryOutputFileName << std::endl;
		return;
	}

	for (const std::pair<const std::string, int>& itemFrequency : groceryItemMap) {
		mainOutputFile << itemFrequency.first << " " << itemFrequency.second << std::endl;
	}
	mainOutputFile.close();

}

/*
 * Grabs the frequency of an item within the grocery list.
 * Parameters:
 * const std::string& nameItem - Constructor for item to be found
 * Return:
 * int - Represents the items frequency to be purchased
 */
int ItemTracker::retrieveFrequencyItem(const std::string& nameItem) const {

	if (groceryItemMap.count(nameItem) > 0) {
		return groceryItemMap.at(nameItem);
	}

	return 0;
}

/*
 * Prints the grocery item list and the frequency of each item to be purchased.
 * Parameters: None
 * Return: None
 */
void ItemTracker::printFrequencyAllItems() const {
	std:: cout << "--- Grocery Item Frequencies List ---" << std::endl;

	for (const std::pair<const std::string, int>& grabFileItem : groceryItemMap) {
		std::cout << std::left << std::setw(15) << grabFileItem.first << " " << grabFileItem.second << std::endl;
	}
}

/*
 * Prints the items on the grocery list as a histogram and a visual representation of their frequencies using a dollar sign ($).
 * Parameters: None
 * Return: None
 */
void ItemTracker::printHistogram() const {
	std::cout << "--- Grocery Item List Histogram ---" << std::endl;

	for (const std::pair<const std::string, int>& grabFileItem : groceryItemMap) {
		std::cout << std::left << std::setw(15) << grabFileItem.first << " ";

		for (int i = 0; i < grabFileItem.second; ++i) {
			std::cout << "$";
		}
		std::cout << std::endl;
	}
}
