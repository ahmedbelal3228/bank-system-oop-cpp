#pragma once

#include <string>
#include <iostream>
using namespace std;

class clsPerson
{

private:
    string _firstName;
    string _lastName;
    string _phone;
    string _email;

    // Constructor - - - - - - - -
public:
    clsPerson(string firstName, string lastName, string email, string phone)
    {

        _firstName = firstName;
        _lastName = lastName;
        _email = email;
        _phone = phone;
    }

    // Setters - - - - - - - -

    void setFirstName(string firstName) { _firstName = firstName; };
    void setLastName(string lastName) { _lastName = lastName; };
    void setPhone(string phone) { _phone = phone; };
    void setEmail(string email) { _email = email; };

    // Setters - - - - - - - -
    string getFirstName() const { return _firstName; }
    string getLastName() const { return _lastName; }
    string getPhone() const { return _phone; }
    string getEmail() const { return _email; }

    // --------------

    string fullName() const
    {
        return _firstName + " " + _lastName;
    }
    void print()
    {
        cout << "\nInfo:";
        cout << "\n___________________";
        cout << "\nFirstName: " << _firstName;
        cout << "\nLastName : " << _lastName;
        cout << "\nFull Name: " << fullName();
        cout << "\nEmail    : " << _email;
        cout << "\nPhone    : " << _phone;
        cout << "\n___________________\n";
    }
};