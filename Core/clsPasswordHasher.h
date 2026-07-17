#pragma once
#include <iostream>
#include <iomanip>
#include <string>
#include <sodium.h>
using namespace std;

class clsPasswordHasher
{

public:
    static string hashPassword(const string &plainPassword)
    {

        // Initialize libsodium before using it
        if (sodium_init() < 0)
            return "";

        // Libsodium will store the complete password hash here.
        char hashedPassword[crypto_pwhash_STRBYTES];

        // Hash the password and generate its salt automatically
        /*
        crypto_pwhash_str() returns:
            0   → hashing succeeded
            -1  → hashing failed
        */
        if (crypto_pwhash_str(hashedPassword, plainPassword.c_str(), plainPassword.length(), crypto_pwhash_OPSLIMIT_INTERACTIVE,
                              crypto_pwhash_MEMLIMIT_INTERACTIVE) != 0)
            return "";

        return hashedPassword;
    }

    static bool verifyPassword(const string &plainPassword, const string &storedHash)
    {
        // return 0 when the password matched the stored hash .
        return crypto_pwhash_str_verify(storedHash.c_str(), plainPassword.c_str(), plainPassword.length()) == 0;
    }
};