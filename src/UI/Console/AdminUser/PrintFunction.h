//
// Created by cew05 on 17/04/2025.
//

#ifndef TIMETABLINGAPP_PRINTFUNCTION_H
#define TIMETABLINGAPP_PRINTFUNCTION_H

#include "../ConsoleApplication.h"


/*
 * PrintFunction usage:
 * PrintFunction<T> func = [](T& obj){
 *      printf("Custom Print String: %d", obj.arg() ...)
 * }
 */

template<typename T>
using PrintFunction = std::function<void(T&)>;

template<typename T>
void printRecordInfo(std::vector<T> _records, PrintFunction<T> _printFunc, int _max = -1)
{
    for (int i = 0; i < _records.size(); i++)
    {
        if (_max > 0 && i >= _max) break;

        _printFunc(_records[i]);
    }
}

template<typename T>
std::vector<T> getRecords(std::unique_ptr<T>(*_getSingle)(int), std::vector<T>(*_getMany)(), int id = -1)
{
    std::unique_ptr<T> ptr = _getSingle(id);
    if (ptr != nullptr) return {*ptr};

    return _getMany();
}

#endif //TIMETABLINGAPP_PRINTFUNCTION_H
