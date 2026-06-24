#include "Dictionary.h"
#include <iostream>

namespace Dictionary
{
    Instance Create(const char* name, int size)
    {
        if (strlen(name) >= DICTNAMEMAXSIZE)
            throw THROW01;

        if (size > DICTMAXSIZE || size <= 0)
            throw THROW02;

        Instance NewDict;
        strcpy_s(NewDict.name, name);
        NewDict.maxsize = size;
        NewDict.size = 0;
        NewDict.dictionary = new Entry[size];

        return NewDict;
    }

    void AddEntry(Instance& inst, Entry ed)
    {
        if (inst.size >= inst.maxsize)
            throw THROW03;

        for (int i = 0; i < inst.size; i++)
        {
            if (inst.dictionary[i].id == ed.id)
                throw THROW04;
        }

        inst.dictionary[inst.size++] = ed;
    }

    void DelEntry(Instance& inst, int id)
    {
        int index = -1;

        for (int i = 0; i < inst.size; i++)
        {
            if (inst.dictionary[i].id == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
            throw THROW06;

        for (int i = index; i < inst.size - 1; i++)
        {
            inst.dictionary[i] = inst.dictionary[i + 1];
        }

        inst.size--;
    }

    void UpdEntry(Instance& inst, int id, Entry new_ed)
    {
        int index = -1;

        for (int i = 0; i < inst.size; i++)
        {
            if (inst.dictionary[i].id == id)
            {
                index = i;
                break;
            }
        }

        if (index == -1)
            throw THROW07;

        for (int i = 0; i < inst.size; i++)
        {
            if (i != index && inst.dictionary[i].id == new_ed.id)
                throw THROW08;
        }

        inst.dictionary[index] = new_ed;
    }

    Entry GetEntry(Instance& inst, int id)
    {
        for (int i = 0; i < inst.size; i++)
        {
            if (inst.dictionary[i].id == id)
                return inst.dictionary[i];
        }

        throw THROW05;
    }

    void Print(Instance& d)
    {
        std::cout << d.name << std::endl;
        for (int i = 0; i < d.size; i++)
        {
            std::cout << d.dictionary[i].id << " "
                << d.dictionary[i].name << std::endl;
        }
        std::cout << "------------------------" << std::endl;
    }

    void Delete(Instance& d)
    {
        delete[] d.dictionary;
        d.dictionary = nullptr;
        d.size = 0;
    }
}