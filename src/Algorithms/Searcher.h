// src/Algorithms/Searcher.h

#ifndef SEARCHER_H
#define SEARCHER_H

#include <vector>
#include <string>
#include "../Models/Transaction.h"

class Searcher
{
public:
    // Menggunakan Binary Search untuk menemukan index pertama dari tanggal
    // Asumsi: Data sudah diurutkan berdasarkan tanggal
    int findFirstIndexByDate(const std::vector<Transaction> &sortedData, const std::string &targetDate)
    {
        int low = 0;
        int high = sortedData.size() - 1;
        int result = -1;

        while (low <= high)
        {
            int mid = low + (high - low) / 2;

            if (sortedData[mid].getDate() == targetDate)
            {
                result = mid;
                high = mid - 1; // Cari ke kiri untuk memastikan ini index PERTAMA
            }
            else if (sortedData[mid].getDate() < targetDate)
            {
                low = mid + 1;
            }
            else
            {
                high = mid - 1;
            }
        }
        return result;
    }
};

#endif // SEARCHER_H