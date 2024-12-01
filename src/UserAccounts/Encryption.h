//
// Created by cew05 on 15/10/2024.
//

#ifndef TIMETABLINGAPP_ENCRYPTION_H
#define TIMETABLINGAPP_ENCRYPTION_H

#include <iostream>
#include <fstream>

#include "../../sqlite3/SQLiteInterface.h"

/**
 *
 */

inline std::string EncryptString(const std::string& _s) {
    std::string key = "beansborisseventeensixtythree";
    std::string res;

    for (int c = 0; c < _s.length(); c++) {
        if (c >= key.length())
            res += char(_s[c] ^ key[c-key.length()]);
        else
            res += char(_s[c] ^ key[c]);
    }

    return res;
}

#endif //TIMETABLINGAPP_ENCRYPTION_H
