#include "Note.h"

#include <iostream>
#include <sstream>
#include <stdexcept>

my::Note::Note() : _surname(), _name(), _phone(), _birth_date{0, 0, 0} {
  std::cout << "\nCreated an empty NOTE object." << std::endl;
}

my::Note::Note(const std::string &surname, const std::string &name,
               const std::string &phone, int day, int month, int year)
    : _surname(surname), _name(name), _phone(), _birth_date{0, 0, 0} {
  setPhone(phone);
  setBirthDate(day, month, year);
  std::cout << "\nCreated a NOTE object:\n" << *this << std::endl;
}

my::Note::Note(const Note &other)
    : _surname(other._surname), _name(other._name), _phone(other._phone),
      _birth_date{other._birth_date[0], other._birth_date[1],
                  other._birth_date[2]} {
  std::cout << "\nCreated a NOTE object (copy constructor):\n"
            << *this << std::endl;
}

my::Note::~Note() {
  std::cout << "\nNOTE destructor called for: " << _surname << " " << _name
            << std::endl;
}

std::string my::Note::getSurname() const { return _surname; }
std::string my::Note::getName() const { return _name; }
std::string my::Note::getPhone() const { return _phone; }

void my::Note::getBirthDate(int date[3]) const {
  for (int i = 0; i < 3; i++)
    date[i] = _birth_date[i];
}

void my::Note::setSurname(const std::string &surname) { _surname = surname; }
void my::Note::setName(const std::string &name) { _name = name; }

void my::Note::setPhone(const std::string &phone) {
  int digits = 0;
  for (std::string::size_type i = 0; i < phone.length(); i++) {
    if (phone[i] >= '0' && phone[i] <= '9')
      digits++;
  }
  if (digits < 3)
    throw std::invalid_argument(
        "The phone number must contain at least three digits.");
  _phone = phone;
}

void my::Note::setBirthDate(int day, int month, int year) {
  if (day < 1 || day > 31 || month < 1 || month > 12 || year < 1)
    throw std::invalid_argument("Invalid date of birth.");

  _birth_date[0] = day;
  _birth_date[1] = month;
  _birth_date[2] = year;
}

my::Note &my::Note::operator=(const Note &other) {
  if (this != &other) {
    _surname = other._surname;
    _name = other._name;
    _phone = other._phone;
    for (int i = 0; i < 3; i++)
      _birth_date[i] = other._birth_date[i];
  }
  return *this;
}

std::ostream &my::operator<<(std::ostream &output, const my::Note &note) {
  int date[3];
  note.getBirthDate(date);
  output << "Surname: " << note.getSurname() << "\nName: " << note.getName()
         << "\nPhone: " << note.getPhone() << "\nDate of birth: "
         << date[0] << "." << date[1] << "." << date[2];
  return output;
}

std::istream &my::operator>>(std::istream &input, my::Note &note) {
  std::string surname;
  std::string name;
  std::string phone;
  std::string dateLine;

  if (!std::getline(input >> std::ws, surname) || !std::getline(input, name) ||
      !std::getline(input, phone) || !std::getline(input, dateLine))
    return input;

  std::istringstream dateInput(dateLine);
  int day;
  int month;
  int year;
  std::string extra;
  if (!(dateInput >> day >> month >> year) || dateInput >> extra) {
    input.setstate(std::ios::failbit);
    return input;
  }

  note.setPhone(phone);
  note.setBirthDate(day, month, year);
  note.setSurname(surname);
  note.setName(name);
  return input;
}
