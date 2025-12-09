// src/Core/Analyzer.h

#ifndef ANALYZER_H
#define ANALYZER_H

#include <vector>
#include <map>
#include <numeric>
#include <cmath>
#include <algorithm>
#include "../Models/Transaction.h"
#include "../Algorithms/Sorter.h"
#include "../Algorithms/Searcher.h"

// Struktur untuk menyimpan hasil analisis
struct AnalysisResult
{
    double totalExpense;
    std::map<std::string, double> categorySummary;
    std::vector<Transaction> anomalies;
    std::string highestCategory;
};

class Analyzer
{
private:
    std::vector<Transaction> transactions; // Data yang akan dianalisis
    Sorter sorter;
    Searcher searcher;

    // Metode internal untuk Deteksi Pola
    std::map<std::string, double> summarizeCategories()
    {
        std::map<std::string, double> summary;
        for (const auto &t : transactions)
        {
            summary[t.getCategory()] += t.getAmount();
        }
        return summary;
    }

    std::vector<Transaction> detectAnomalies(double overallAvg)
    {
        std::vector<Transaction> anomalies;
        // Contoh sederhana: Transaksi dianggap anomali jika lebih dari 3x rata-rata umum
        double threshold = 3.0 * overallAvg;

        if (overallAvg == 0)
            return anomalies;

        for (const auto &t : transactions)
        {
            if (t.getAmount() > threshold)
            {
                anomalies.push_back(t);
            }
        }
        return anomalies;
    }

public:
    Analyzer(std::vector<Transaction> &data) : transactions(data) {}

    // Metode utama untuk menjalankan semua analisis
    AnalysisResult runAnalysis()
    {
        // 1. Sorting Data (wajib untuk Binary Search dan Analisis Tren)
        sorter.mergeSort(transactions);

        // 2. Hitung Total dan Rata-rata
        double total = 0.0;
        if (!transactions.empty())
        {
            total = std::accumulate(transactions.begin(), transactions.end(), 0.0,
                                    [](double sum, const Transaction &t)
                                    { return sum + t.getAmount(); });
        }
        double overallAvg = transactions.empty() ? 0.0 : total / transactions.size();

        // 3. Deteksi Pola Lanjutan
        std::map<std::string, double> summary = summarizeCategories();
        std::vector<Transaction> anomalies = detectAnomalies(overallAvg);

        // 4. Temukan Kategori Terbesar
        std::string highestCat = "N/A";
        double maxAmount = 0.0;
        for (const auto &pair : summary)
        {
            if (pair.second > maxAmount)
            {
                maxAmount = pair.second;
                highestCat = pair.first;
            }
        }

        // 5. Isi dan Kembalikan Hasil
        return AnalysisResult{
            total,
            summary,
            anomalies,
            highestCat};
    }

    // Metode publik untuk Pencarian (menggunakan Binary Search)
    std::vector<Transaction> searchByDate(const std::string &targetDate)
    {
        std::vector<Transaction> foundTransactions;
        // Pastikan data sudah terurut sebelum memanggil Binary Search
        // Jika belum terurut, panggil sorter.mergeSort(transactions);

        int firstIndex = searcher.findFirstIndexByDate(transactions, targetDate);

        if (firstIndex != -1)
        {
            // Setelah index pertama ditemukan, lakukan linear search ke depan
            // untuk menemukan semua transaksi pada tanggal yang sama
            for (size_t i = firstIndex; i < transactions.size(); ++i)
            {
                if (transactions[i].getDate() == targetDate)
                {
                    foundTransactions.push_back(transactions[i]);
                }
                else
                {
                    break; // Tanggal sudah berbeda karena data terurut
                }
            }
        }
        return foundTransactions;
    }
};

#endif // ANALYZER_H