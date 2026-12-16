#pragma once
#include <string>

using namespace std;

class CompareString
{
public:
    bool operator()(const string &word, const string &token) const
    {
        return (word > token);
    }
};