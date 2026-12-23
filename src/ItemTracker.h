/*
 * ItemTracker.h
 *
 *  Created on: Dec 10, 2026
 *      Author: Alyssa MacDonald
 *      Purpose: Header File that builds the grocery item list and maps it to its variables and histogram
 */

#ifndef ITEMTRACKER_H_
#define ITEMTRACKER_H_

#include <map>
#include <string>

class ItemTracker {
private:
	// Main mapping system for storing each grocery item and is concurrent purchase count
	std::map<std::string, int> groceryItemMap;

	/*
	 * Reads the grocery items from the input file and adds them to groceryItemMap.
	 * Parameters:
	 * const std:: string& groceryInputFileName - The name of the file that needs to be read
	 * Return: None
	 */
	void dataLoadFile(const std::string& groceryInputFileName);

	/*
	 * Places all items in a written log of the items names and the frequencies to ensure there is a backup file.
	 * Parameters:
	 * const std::string& groceryOutputFileName - Name of output file for backup
	 * Return: None
	 */
	void backupFile(const std::string& groceryOutputFileName) const;

public:
	/*
	 * Builds an ItemTracker object, loads the data into program, and creates the backup file.
	 * Parameters:
	 * const std::string& groceryInputFileName - The name of the input file text reader
	 * const std::string& groceryOutputFileName - The name of the main backup file to create
	 * Return: None
	 */
	ItemTracker(const std::string& groceryInputFileName, const std::string& groceryOutputFileName);

	/*
	 * Retrieves the frequency of a specific item in grocery.
	 * Parameters:
	 * const std::string& nameItem - Item name to be searched for
	 * Return: int - representing the frequency of the item that is purchased
	 */
	int retrieveFrequencyItem(const std::string& nameItem) const;

	/*
	 * Prints the grocery items and the frequency of their purchases.
	 * Parameters: None
	 * Return: None
	 */
	void printFrequencyAllItems() const;

	/*
	 * Prints all of the items in grocery along with the visual representation of a dollar sign histogram of their frequencies.
	 * Parameters: None
	 * Return: None
	 */
	void printHistogram() const;

};

#endif /* ITEMTRACKER_H_ */
