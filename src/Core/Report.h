// src/Core/Report.h

#ifndef REPORT_H
#define REPORT_H

#include <iostream>
#include <iomanip>
#include <map>
#include <vector>
#include "../Models/Transaction.h"
#include "Analyzer.h" // Menggunakan AnalysisResult

class Report
{
public:
    void displaySummary(const AnalysisResult &results) const
    {
        std::cout << "\n--- Ringkasan Umum ---" << std::endl;
        std::cout << "Total Keseluruhan Pengeluaran : Rp " << std::fixed << std::setprecision(2) << results.totalExpense << std::endl;
        std::cout << "Kategori Paling Dominan      : " << results.highestCategory << std::endl;

        std::cout << "\n--- Rincian Per Kategori ---" << std::endl;
        for (const auto &pair : results.categorySummary)
        {
            std::cout << "- " << std::setw(15) << std::left << pair.first
                      << ": Rp " << std::fixed << std::setprecision(2) << pair.second << std::endl;
        }

        std::cout << "\n--- Deteksi Anomali (Pengeluaran Tidak Wajar) ---" << std::endl;
        if (results.anomalies.empty())
        {
            std::cout << "Tidak ada anomali pengeluaran yang terdeteksi." << std::endl;
        }
        else
        {
            std::cout << results.anomalies.size() << " transaksi anomali ditemukan:" << std::endl;
            for (const auto &t : results.anomalies)
            {
                t.printDetails();
            }
        }
    }

    // Metode lain bisa ditambahkan, seperti exportReport(filename)
};

#endif // REPORT_H