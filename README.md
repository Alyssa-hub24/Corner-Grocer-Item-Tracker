# Corner-Grocer-Item-Tracker
A C++ program that counts user purchases, searches for items, and displays their grocery list as a histogram. Below is the links to each of the programs files:

- **[View Core Logic & Data Processing (`ItemTracker.cpp`)](./ItemTracker.cpp)**
- **[View Class Header & Encapsulation (`ItemTracker.h`)](./ItemTracker.h)**
- **[View Main Application Entry (`Main.cpp`)](./main.cpp)**
- **[View Automated Output Data (`frequency.dat`)](./frequency.dat)**

**Project Summary**

The Corner Grocer Program was created to count user purchases, search for items, and display their grocery list and a histogram. By utilizing ItemTracker.h, ItemTracker.cpp, and main.cpp, I was able to build a working system that validates items and proceeds to 4 main menu options. By creating public and private fields, I distinguished between system constructors and user-defined actions. I designed groceryItemMap, dataLoadFile(), and backupFile() as private members to prevent errors in main.cpp during file loading, missed item counts, or backing up a file during the wrong processes. I kept ItemTracker(), retrieveFrequencyItem(), printFrequencyAllItems(), and printHistogram() as public members to control the main menu for options 1 through 3. This ensures that the files underneath and file creation are not altered during processing. Finally, I added option 4 to exit the application and display a user-friendly message.

**Implementation of the Code**

To ensure that each item and its duplicates remain separate and are counted while the system processes and sorts items alphabetically, I implemented std::map<std::string, int>. This is shown in the frequency.dat file, which lists the items in alphabetical order with their frequencies. The ItemTracker constructor automatically creates the frequency.dat file on launch without requiring user-defined action. As requested, I created a function that capitalizes the first letter of an item while keeping the rest lowercase using itemCapitalized(). I also included input validation for each menu option with commented feedback for each, using primarily std::cin.clear() and std::cin.ignore(1000, '\n').

**Challenges & Future Improvements**

When compiling, I had several errors because Eclipse required ISO C++11. To fix this issue, I searched for how to change the dialect settings in the IDE. I found that adding -std=c++11 works well for this program's functions. This program runs without errors and lets users search for and view their grocery list. In future updates, I could enhance the program by adding error handling for a missing input file.

**Transferable Skills & Maintainability**

Compiling this project strengthened my core object-oriented programming concepts and reinforced separating class declarations (.h) from implementation (.cpp), managing key-value pairs with std::map, and writing defensive input validation. By adding user-friendly comments, I enable other developers to read, interpret, and extend the code without errors during handoffs.

**Main C++ Code Used for Data Aggregation & Backup Filing**

- Main aggregation section (dataLoadFile):

```sql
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
```

- Main Backup Filing System (backupFile):

```sql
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
```
