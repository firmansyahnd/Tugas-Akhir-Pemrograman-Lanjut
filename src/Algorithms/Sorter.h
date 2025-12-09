// src/Algorithms/Sorter.h

#ifndef SORTER_H
#define SORTER_H

#include <vector>
#include <algorithm>
#include "../Models/Transaction.h"

class Sorter
{
private:
    // FUNGSI INI TELAH DIPERBAIKI MENGGUNAKAN COPY CONSTRUCTOR/RANGE CONSTRUCTOR
    void merge(std::vector<Transaction> &data, int low, int mid, int high)
    {

        // --- PERBAIKAN DI SINI ---
        // Buat array temporary L dan R menggunakan range constructor
        // Ini menghindari pemanggilan default constructor Transaction::Transaction()

        // Vektor L: data[low] hingga data[mid]
        std::vector<Transaction> L(data.begin() + low, data.begin() + mid + 1);

        // Vektor R: data[mid+1] hingga data[high]
        std::vector<Transaction> R(data.begin() + mid + 1, data.begin() + high + 1);

        int i = 0;   // Index awal sub-array L
        int j = 0;   // Index awal sub-array R
        int k = low; // Index awal sub-array gabungan di array data

        // Gabungkan kembali sub-array L dan R ke data[low..high]
        while (i < L.size() && j < R.size())
        {
            // Membandingkan menggunakan operator< dari Transaction.h
            if (L[i] < R[j])
            {
                data[k] = L[i];
                i++;
            }
            else
            {
                data[k] = R[j];
                j++;
            }
            k++;
        }

        // Salin sisa elemen dari L (jika ada)
        while (i < L.size())
        {
            data[k] = L[i];
            i++;
            k++;
        }

        // Salin sisa elemen dari R (jika ada)
        while (j < R.size())
        {
            data[k] = R[j];
            j++;
            k++;
        }
    }

    // Fungsi rekursif utama Merge Sort (TIDAK ADA PERUBAHAN)
    void sortRecursive(std::vector<Transaction> &data, int low, int high)
    {
        if (low >= high)
            return;

        int mid = low + (high - low) / 2;

        sortRecursive(data, low, mid);
        sortRecursive(data, mid + 1, high);
        merge(data, low, mid, high);
    }

public:
    // Metode publik untuk memulai sorting (TIDAK ADA PERUBAHAN)
    void mergeSort(std::vector<Transaction> &data)
    {
        if (!data.empty())
        {
            sortRecursive(data, 0, data.size() - 1);
        }
    }
};

#endif // SORTER_H