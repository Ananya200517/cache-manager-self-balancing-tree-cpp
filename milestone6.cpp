/**
*
* milestone6.cpp : This file contains the 'main' function. Program execution begins and ends there.
*
* Based on milestone5.cpp:
* 09/23/24 - Created by ChatGPT with prompt "write C++ program reads and parses the file: milestone5_config.json"
* 1/10/2025 - modified by H. Hui; added separate files, DEFINE and comments
* 1/13/2025 - modified by H. Hui; moved DoublyLinkedList print methods to main as functions; added code to remove oldest nodes
* 1/14/2025 - modified by H. Hui; modified print functions to print full address fields
* 6/9/2025  - modified by H. Hui; modified processTestCase to execute tree commands: height, traversals, etc.
* 3/17/2025 - modified by A. Kothari; updated for Milestone 6:
*             - CONFIG_FILE renamed to milestone6_config.json
*             - JSON root changed from "Milestone5" to "Milestone6"
*             - Uses CacheManager with SelfBalancingTree (AVL).
*/

#define _CRT_SECURE_NO_WARNINGS
#define CONFIG_FILE "milestone6_config.json"

#include <iostream>
#include <fstream>
#include <string>

#include "json.hpp"
#include "cache_manager.h"

using json = nlohmann::json;

// Global variable to be used for logging output
std::ofstream _outFile;

/**
* getOutFile
*/
std::ofstream& getOutFile() {
    return _outFile;
}

/**
* setOutFile
*/
void setOutFile(const std::string& filePath) {
    // Close the current file if it's already open
    if (_outFile.is_open()) {
        _outFile.close();
    }

    // Open the new file
    _outFile.open(filePath);
    if (!_outFile.is_open()) {
        std::cerr << "Failed to open file: " << filePath << std::endl;
    }
}

/**
 * @brief Logs a message to both the console and the output file.
 */
void logToFileAndConsole(std::string message) {
    std::ofstream& outFile = getOutFile();

    std::cout << message << std::endl;  // Print to console 
    outFile << message << std::endl;    // Write to file
}

/**
*
* processTestCase
*
* function to process test cases, based upon test data in json format
*/
void processTestCase(CacheManager* cacheManager, const std::string& testCaseName, const json& testCaseArray) {
    logToFileAndConsole("\nProcessing " + testCaseName + " commands:\n\n");

    for (size_t i = 0; i < testCaseArray.size(); ++i) {
        const json& entry = testCaseArray[i];

        for (json::const_iterator it = entry.begin(); it != entry.end(); ++it) {
            const std::string& actionName = it.key();
            const json& details = it.value();

            if (actionName == "isEmpty") {
                logToFileAndConsole("Calling isEmpty().");
                bool result = cacheManager->isEmpty();
                logToFileAndConsole("isEmpty returned: " + std::to_string(result));
            }
            else if (actionName == "contains") {
                int key = details["key"];
                logToFileAndConsole("Calling contains(" + std::to_string(key) + ").");
                bool result = cacheManager->contains(key);
                logToFileAndConsole("contains(" + std::to_string(key) + ") returned: " + std::to_string(result));
            }
            else if (actionName == "getSize") {
                logToFileAndConsole("Calling getSize().");
                int result = cacheManager->getSize();
                logToFileAndConsole("getSize returned: " + std::to_string(result));
            }
            else if (actionName == "add") {
                int key = details["key"];
                logToFileAndConsole("Calling add(" + std::to_string(key) + ").");
                DllNode* newDllNode = new DllNode(
                    key,
                    details["fullName"],
                    details["address"],
                    details["city"],
                    details["state"],
                    details["zip"]
                );
                cacheManager->add(key, newDllNode);
                logToFileAndConsole("Successfully added: " + std::to_string(key));
            }
            else if (actionName == "remove") {
                int key = details["key"];
                logToFileAndConsole("Calling remove(" + std::to_string(key) + ")");
                cacheManager->remove(key);
                logToFileAndConsole("Successfully removed: " + std::to_string(key));
            }
            else if (actionName == "getHeightOfTree") {
                logToFileAndConsole("Calling getHeightOfTree");
                int height = cacheManager->getBst()->getHeightOfTree();
                logToFileAndConsole("Successfully retrieved height of tree: " + std::to_string(height));
            }
            else if (actionName == "printBreadthFirst") {
                logToFileAndConsole("Calling printBreadthFirst");
                cacheManager->getBst()->printBreadthFirst();
                logToFileAndConsole("Successfully printed tree breadth first");
            }
            else if (actionName == "printDepthFirst") {
                logToFileAndConsole("Calling printDepthFirst");
                cacheManager->getBst()->printDepthFirst();
                logToFileAndConsole("Successfully printed tree depth first");
            }
            else if (actionName == "printInOrder") {
                logToFileAndConsole("Calling printInOrder");
                cacheManager->getBst()->printInOrder();
                logToFileAndConsole("Successfully printed tree inorder");
            }
            else if (actionName == "printPostOrder") {
                logToFileAndConsole("Calling printPostOrder");
                cacheManager->getBst()->printPostOrder();
                logToFileAndConsole("Successfully printed tree post order");
            }
            else if (actionName == "printPreOrder") {
                logToFileAndConsole("Calling printPreOrder");
                cacheManager->getBst()->printPreOrder();
                logToFileAndConsole("Successfully printed tree pre order");
            }
            else if (actionName == "clear") {
                logToFileAndConsole("Calling clear()");
                cacheManager->clear();
                logToFileAndConsole("Successfully called clear.");
            }
            else if (actionName == "printSort") {
                bool ascending = true;
                std::string value = details["ascending"];
                if (value == "true") {
                    logToFileAndConsole("Calling printSort(ascending)");
                }
                else {
                    ascending = false;
                    logToFileAndConsole("Calling printSort(descending)");
                }

                cacheManager->printSort(ascending);
                logToFileAndConsole("Successfully called printSort.");
            }
            else if (actionName == "printRange") {
                int lowValue = details["low"];
                int highValue = details["high"];

                logToFileAndConsole("Calling printRange(" +
                                    std::to_string(lowValue) + ", " +
                                    std::to_string(highValue) + ")");
                cacheManager->printRange(lowValue, highValue);
                logToFileAndConsole("Successfully called printRange.");
            }
            else if (actionName == "printCache") {
                logToFileAndConsole("Calling printCache");
                cacheManager->printCache();
                logToFileAndConsole("Successfully printed cache\n");
            }
            else {
                // default - don't know this command
                logToFileAndConsole("Encountered unknown command:" + actionName + ".  Check commands in json file");
            }
        }
    }
    logToFileAndConsole("\n\nFinished processing testcase: " + testCaseName + ".\n\n");
}

/**
* main
*/
int main() {
    // Load the config file
    std::ifstream configFile(CONFIG_FILE);
    if (!configFile.is_open()) {
        std::cerr << "Error opening config file!" << std::endl;
        return 1;
    }

    json config;
    configFile >> config;

    // Retrieve file paths from the config (Milestone6 root)
    std::string inputFilePath  = config["Milestone6"][0]["files"][0]["inputFile"];
    std::string outputFilePath = config["Milestone6"][0]["files"][0]["outputFile"];
    std::string errorFilePath  = config["Milestone6"][0]["files"][0]["errorLogFile"];

    // Retrieve hash table size and FIFO size from the config file
    int HASH_SIZE = config["Milestone6"][0]["defaultVariables"][0]["hashTableSize"];
    int FIFO_SIZE = config["Milestone6"][0]["defaultVariables"][0]["FIFOListSize"];

    // create the cache manager
    CacheManager* cacheManager = new CacheManager(FIFO_SIZE, HASH_SIZE);

    // Load the JSON test file (milestone6.json)
    std::ifstream inputFile(inputFilePath);
    if (!inputFile.is_open()) {
        std::cerr << "Failed to open the file: " << inputFilePath << ".\n";
        return 1;
    }

    // Open up the outfile and set the output file path using the setter
    setOutFile(outputFilePath);

    // Get the output file (unused directly here but kept for consistency)
    std::ofstream& outFile = getOutFile();

    json data;
    inputFile >> data;

    // Process the test cases in the json file
    for (size_t i = 0; i < data["cacheManager"].size(); ++i) {
        const json& testCase = data["cacheManager"][i];
        for (json::const_iterator it = testCase.begin(); it != testCase.end(); ++it) {
            const std::string& testCaseName = it.key();
            const json& testCaseArray = it.value();
            processTestCase(cacheManager, testCaseName, testCaseArray);

            // clear cache manager out for the next test case
            cacheManager->clear();
        }
    }

    // Close files
    configFile.close();
    inputFile.close();
    outFile.close();

    logToFileAndConsole("\n\nEnd of unit tests");
    return 0;
}
