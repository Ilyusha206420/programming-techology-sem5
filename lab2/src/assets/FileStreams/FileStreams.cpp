#include "FileStreams.h"

#include <cctype>
#include <fstream>
#include <iostream>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>

namespace {
void processFile(const std::string &fileName) {
  std::ifstream file(fileName.c_str());
  if (!file)
    throw std::runtime_error("Could not open file: " + fileName);

  std::ostringstream fileContents;
  fileContents << file.rdbuf();
  if (file.bad())
    throw std::runtime_error("Error reading file: " + fileName);

  const char *digitWords[10] = {"zero",  "one", "two", "three", "four",
                                "five", "six", "seven", "eight", "nine"};
  std::istringstream source(fileContents.str());
  std::ostringstream result;
  char symbol;
  bool afterSentenceEnd = false;

  while (source.get(symbol)) {
    if (afterSentenceEnd && std::isspace(static_cast<unsigned char>(symbol)))
      continue;

    if (symbol >= '0' && symbol <= '9') {
      result << digitWords[symbol - '0'];
      afterSentenceEnd = false;
    } else {
      result << symbol;
      afterSentenceEnd = symbol == '.' || symbol == '!' || symbol == '?';
      if (afterSentenceEnd)
        result << '\n';
    }
  }

  std::string processedText = result.str();
  if (!processedText.empty() &&
      processedText[processedText.length() - 1] != '\n')
    processedText += '\n';
  std::cout << "\nProcessed file output:\n" << processedText << std::endl;
}

void printMenu() {
  std::cout << "\nTask 2. File and string streams"
            << "\n1 - Process a text file"
            << "\n9 - Show menu"
            << "\n0 - Exit" << std::endl;
}
} 

void my::runFileStreamsTask() {
  bool running = true;
  printMenu();

  while (running) {
    std::string choiceLine;
    std::cout << "\nYour choice: ";
    if (!std::getline(std::cin, choiceLine))
      break;

    std::istringstream choiceInput(choiceLine);
    int choice;
    std::string extra;
    if (!(choiceInput >> choice) || choiceInput >> extra) {
      std::cout << "\nInvalid input. Enter a menu option."
                << std::endl;
      continue;
    }

    switch (choice) {
    case 1: {
      std::string fileName;
      std::cout << "\nEnter a file name: ";
      if (!std::getline(std::cin, fileName)) {
        running = false;
        break;
      }
      try {
        processFile(fileName);
      } catch (const std::runtime_error &error) {
        std::cout << "\nError: " << error.what() << std::endl;
      } catch (const std::bad_alloc &) {
        std::cout << "\nError: not enough memory to process the file."
                  << std::endl;
      }
      break;
    }
    case 9:
      printMenu();
      break;
    case 0:
      running = false;
      break;
    default:
      std::cout << "\nInvalid menu option." << std::endl;
    }
  }
}
