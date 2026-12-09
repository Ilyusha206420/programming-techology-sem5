#include "StandardStreams.h"

#include <cstddef>
#include <iostream>
#include <limits>
#include <new>
#include <sstream>
#include <stdexcept>
#include <string>

#include "../Note/Note.h"

namespace {
void printMenu() {
  std::cout << "\nTask 1. Standard streams"
            << "\n1 - Add a note"
            << "\n2 - Show notes sorted by the first three phone digits"
            << "\n3 - Find a person by surname"
            << "\n4 - Edit a note by ID"
            << "\n9 - Show menu"
            << "\n0 - Exit" << std::endl;
}

int getPhonePrefix(const my::Note &note) {
  std::string phone = note.getPhone();
  int prefix = 0;
  int digits = 0;
  for (std::string::size_type i = 0; i < phone.length() && digits < 3; i++) {
    if (phone[i] >= '0' && phone[i] <= '9') {
      prefix = prefix * 10 + phone[i] - '0';
      digits++;
    }
  }
  return prefix;
}

void sortNotes(my::Note **notes, std::size_t count) {
  for (std::size_t i = 0; i < count; i++) {
    for (std::size_t j = 0; j + 1 < count - i; j++) {
      if (getPhonePrefix(*notes[j]) > getPhonePrefix(*notes[j + 1])) {
        my::Note *temp = notes[j];
        notes[j] = notes[j + 1];
        notes[j + 1] = temp;
      }
    }
  }
}

void reserveNotes(my::Note **&notes, std::size_t count,
                  std::size_t &capacity) {
  if (count < capacity)
    return;

  std::size_t newCapacity = capacity == 0 ? 4 : capacity + 4;
  my::Note **newNotes = new my::Note *[newCapacity];
  for (std::size_t i = 0; i < count; i++)
    newNotes[i] = notes[i];
  delete[] notes;
  notes = newNotes;
  capacity = newCapacity;
}

void addNote(my::Note **&notes, std::size_t &count, std::size_t &capacity) {
  my::Note note;
  std::cout << "\nEnter surname, name, and phone number, each on a new line."
               "\nEnter the birth day, month, and year on one line:"
            << std::endl;
  std::cin >> note;
  if (!std::cin) {
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    throw std::invalid_argument(
        "Could not read the note. Check the date format.");
  }

  reserveNotes(notes, count, capacity);
  notes[count] = new my::Note(note);
  count++;
  sortNotes(notes, count);
  std::cout << "\nNote added." << std::endl;
}

void printNotes(my::Note **notes, std::size_t count) {
  if (count == 0) {
    std::cout << "\nThere are no notes yet." << std::endl;
    return;
  }

  sortNotes(notes, count);
  for (std::size_t i = 0; i < count; i++)
    std::cout << "\nNote " << i + 1 << ":\n" << *notes[i] << std::endl;
}

void findBySurname(my::Note **notes, std::size_t count) {
  std::string surname;
  std::cout << "\nEnter a surname to search for: ";
  if (!std::getline(std::cin >> std::ws, surname))
    throw std::runtime_error("Could not read the surname.");

  bool found = false;
  for (std::size_t i = 0; i < count; i++) {
    if (notes[i]->getSurname() == surname) {
      std::cout << "\nNote found:\n" << *notes[i] << std::endl;
      found = true;
    }
  }
  if (!found)
    std::cout << "\nNo person with that surname was found." << std::endl;
}

void editNote(my::Note **notes, std::size_t count) {
  if (count == 0) {
    std::cout << "\nThere are no notes to edit." << std::endl;
    return;
  }

  sortNotes(notes, count);
  std::cout << "\nNotes:";
  for (std::size_t i = 0; i < count; i++)
    std::cout << "\nID " << i + 1 << ":\n" << *notes[i];

  std::string inputLine;
  std::cout << "\nEnter the ID of the note to edit: ";
  if (!std::getline(std::cin >> std::ws, inputLine))
    throw std::runtime_error("Could not read the note ID.");

  std::istringstream idInput(inputLine);
  long long id;
  std::string extra;
  if (!(idInput >> id) || idInput >> extra || id < 1 ||
      static_cast<unsigned long long>(id) > count)
    throw std::invalid_argument("The selected note ID does not exist.");

  std::cout << "\nChoose what to change:"
            << "\n1 - Surname"
            << "\n2 - Name"
            << "\n3 - Phone"
            << "\n4 - Date of birth"
            << "\n5 - All fields"
            << "\n0 - Cancel" << std::endl
            << "\nYour choice: ";
  if (!std::getline(std::cin, inputLine))
    throw std::runtime_error("Could not read the edit option.");

  std::istringstream editInput(inputLine);
  int field;
  if (!(editInput >> field) || editInput >> extra)
    throw std::invalid_argument("Invalid edit option.");
  if (field == 0)
    return;

  my::Note *note = notes[id - 1];
  std::string newValue;
  switch (field) {
  case 1:
    std::cout << "\nEnter the new surname: ";
    if (!std::getline(std::cin >> std::ws, newValue))
      throw std::runtime_error("Could not read the surname.");
    note->setSurname(newValue);
    break;
  case 2:
    std::cout << "\nEnter the new name: ";
    if (!std::getline(std::cin >> std::ws, newValue))
      throw std::runtime_error("Could not read the name.");
    note->setName(newValue);
    break;
  case 3:
    std::cout << "\nEnter the new phone number: ";
    if (!std::getline(std::cin >> std::ws, newValue))
      throw std::runtime_error("Could not read the phone number.");
    note->setPhone(newValue);
    break;
  case 4: {
    std::cout << "\nEnter the new birth day, month, and year: ";
    if (!std::getline(std::cin, inputLine))
      throw std::runtime_error("Could not read the date of birth.");

    std::istringstream dateInput(inputLine);
    int day;
    int month;
    int year;
    if (!(dateInput >> day >> month >> year) || dateInput >> extra)
      throw std::invalid_argument("Enter the date as day month year.");
    note->setBirthDate(day, month, year);
    break;
  }
  case 5: {
    my::Note updatedNote;
    std::cout << "\nEnter the updated surname, name, and phone number, each "
                 "on a new line."
                 "\nEnter the birth day, month, and year on one line:"
              << std::endl;
    std::cin >> updatedNote;
    if (!std::cin) {
      std::cin.clear();
      std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
      throw std::invalid_argument(
          "Could not read the note. Check the date format.");
    }
    *note = updatedNote;
    break;
  }
  default:
    throw std::invalid_argument("Invalid edit option.");
  }

  sortNotes(notes, count);
  std::cout << "\nUpdated note:\n" << *note << std::endl;
}

} // namespace

void my::runStandardStreamsTask() {
  my::Note **notes = nullptr;
  std::size_t count = 0;
  std::size_t capacity = 0;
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
    case 1:
      try {
        addNote(notes, count, capacity);
      } catch (const std::invalid_argument &error) {
        std::cout << "\nError: " << error.what() << std::endl;
      } catch (const std::bad_alloc &) {
        std::cout << "\nError: could not allocate memory for the note."
                  << std::endl;
      }
      break;
    case 2:
      printNotes(notes, count);
      break;
    case 3:
      try {
        findBySurname(notes, count);
      } catch (const std::runtime_error &error) {
        std::cout << "\nError: " << error.what() << std::endl;
        if (std::cin.eof())
          running = false;
      }
      break;
    case 4:
      try {
        editNote(notes, count);
      } catch (const std::invalid_argument &error) {
        std::cout << "\nError: " << error.what() << std::endl;
      } catch (const std::runtime_error &error) {
        std::cout << "\nError: " << error.what() << std::endl;
        if (std::cin.eof())
          running = false;
      } catch (const std::bad_alloc &) {
        std::cout << "\nError: not enough memory to edit the note."
                  << std::endl;
      }
      break;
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

  for (std::size_t i = 0; i < count; i++)
    delete notes[i];
  delete[] notes;
}
