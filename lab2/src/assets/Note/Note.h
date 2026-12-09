#pragma once

#include <iosfwd>
#include <string>

namespace my {
class Note {
public:
  Note();
  Note(const std::string &surname, const std::string &name,
       const std::string &phone, int day, int month, int year);
  Note(const Note &other);
  ~Note();

  std::string getSurname() const;
  std::string getName() const;
  std::string getPhone() const;
  void getBirthDate(int date[3]) const;

  void setSurname(const std::string &surname);
  void setName(const std::string &name);
  void setPhone(const std::string &phone);
  void setBirthDate(int day, int month, int year);

  Note &operator=(const Note &other);

  friend std::ostream &operator<<(std::ostream &output, const Note &note);
  friend std::istream &operator>>(std::istream &input, Note &note);

private:
  std::string _surname;
  std::string _name;
  std::string _phone;
  int _birth_date[3];
};
}
