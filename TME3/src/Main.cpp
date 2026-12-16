
#include <iostream>
#include <vector>
#include <list>
#include <map>
#include <algorithm>

#include "GPL_2_text.h"
#include "Timer.h"
#include "CompareString.h"

using namespace std;

namespace vector_bench
{
    void backInsert()
    {
        vector<string> text;
        const char **p = &GPL_2_text[0];

        while (*p != NULL)
        {
            text.push_back(*p);
            ++p;
        }

        cout << endl
             << "Vector size = " << text.size() << endl;
        sort(text.begin(), text.end());

        for (size_t i = 0; i < text.size(); ++i)
        {
            cout << text.at(i) << " ";
        }
        cout << endl;
    }

    void frontInsert()
    {
        vector<string> text;
        const char **p = &GPL_2_text[0];

        while (*p != NULL)
        {
            text.insert(text.begin(), *p);
            ++p;
        }

        cout << endl
             << "Vector size = " << text.size() << endl;
        sort(text.begin(), text.end());

        for (size_t i = 0; i < text.size(); ++i)
        {
            cout << text.at(i) << " ";
        }
        cout << endl;
    }

    void sortEachInsert()
    {
        vector<string> text;
        const char **p = &GPL_2_text[0];

        while (*p != NULL)
        {
            text.push_back(*p);
            ++p;
            sort(text.begin(), text.end());
        }

        cout << endl
             << "Vector size = " << text.size() << endl;

        for (size_t i = 0; i < text.size(); ++i)
        {
            cout << text.at(i) << " ";
        }
        cout << endl;
    }

}

namespace list_bench
{
    void backInsert()
    {
        list<string> text;
        const char **p = &GPL_2_text[0];

        while (*p != NULL)
        {
            text.push_back(*p);
            ++p;
        }

        cout << endl
             << "List size = " << text.size() << endl;
        text.sort();

        for (list<string>::iterator it = text.begin(); it != text.end(); ++it)
        {
            cout << *it << " ";
        }
        cout << endl;
    }

    void frontInsert()
    {
        list<string> text;
        const char **p = &GPL_2_text[0];

        while (*p != NULL)
        {
            text.insert(text.begin(), *p);
            ++p;
        }

        cout << endl
             << "List size = " << text.size() << endl;
        text.sort();

        for (list<string>::iterator it = text.begin(); it != text.end(); ++it)
        {
            cout << *it << " ";
        }
        cout << endl;
    }

    void sortEachInsert()
    {
        list<string> text;
        const char **p = &GPL_2_text[0];

        while (*p != NULL)
        {
            text.push_back(*p);
            ++p;
            text.sort();
        }

        cout << endl
             << "List size = " << text.size() << endl;

        for (list<string>::iterator it = text.begin(); it != text.end(); ++it)
        {
            cout << *it << " ";
        }
        cout << endl;
    }

}

namespace map_bench
{
    void word_count()
    {
        map<string, int, CompareString> dict;
        const char **p = &GPL_2_text[0];
        int size_acc = 0;
        while (*p != NULL)
        {
            dict[*p] += 1;
            ++p;
        }

        for (map<string, int, CompareString>::iterator it = dict.begin(); it != dict.end(); ++it)
        {
            size_acc += it->second;
            cout << it->first << " : " << it->second << endl;
        }

        cout << "Map.size() = " << dict.size() << "  Map accumulated size = " << size_acc << endl;
    }
}
int main()
{
    Timer vector_time_bi, vector_time_fi, vector_time_sei;
    Timer list_time_bi, list_time_fi, list_time_sei;

    vector_time_bi.start();
    vector_bench::backInsert();
    vector_time_bi.stop();

    vector_time_fi.start();
    vector_bench::frontInsert();
    vector_time_fi.stop();

    vector_time_sei.start();
    vector_bench::sortEachInsert();
    vector_time_sei.stop();

    list_time_bi.start();
    list_bench::backInsert();
    list_time_bi.stop();

    list_time_fi.start();
    list_bench::frontInsert();
    list_time_fi.stop();

    list_time_sei.start();
    list_bench::sortEachInsert();
    list_time_sei.stop();

    map_bench::word_count();

    cout << endl;
    cout << "(Vector) Temps d'excution backInsert     : " << vector_time_bi << endl;
    cout << "(Vector) Temps d'excution frontInsert    : " << vector_time_fi << endl;
    cout << "(Vector) Temps d'excution sortEachInsert : " << vector_time_sei << endl;

    cout << endl;
    cout << "(List)   Temps d'excution backInsert     : " << list_time_bi << endl;
    cout << "(List)   Temps d'excution frontInsert    : " << list_time_fi << endl;
    cout << "(List)   Temps d'excution sortEachInsert : " << list_time_sei << endl;

    return 0;
}
