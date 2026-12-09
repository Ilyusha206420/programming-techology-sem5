#include <iostream>
#include <sstream>
#include <string>

#include "assets/FileStreams/FileStreams.h"
#include "assets/StandardStreams/StandardStreams.h"

int main() {
  while (true) {
    std::cout << "\nSelect an assignment:"
              << "\n1 - Standard streams (NOTE)"
              << "\n2 - File and string streams"
              << "\n0 - Exit" << std::endl
              << "\nYour choice: ";

    std::string choiceLine;
    if (!std::getline(std::cin, choiceLine))
      return 0;

    std::istringstream choiceInput(choiceLine);
    int choice;
    std::string extra;
    if (!(choiceInput >> choice) || choiceInput >> extra) {
      std::cout << "\nInvalid input. Enter 1, 2, or 0." << std::endl;
      continue;
    }

    switch (choice) {
    case 1:
      my::runStandardStreamsTask();
      return 0;
    case 2:
      my::runFileStreamsTask();
      return 0;
    case 0:
      return 0;
    default:
      std::cout << "\nInvalid option. Select assignment 1 or 2."
                << std::endl;
    }
  }
}
