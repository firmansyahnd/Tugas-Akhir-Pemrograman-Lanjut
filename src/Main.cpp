// src/Main.cpp

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include "../src/Models/Transaction.h"
#include "../src/Core/Analyzer.h"
#include "../src/Core/Report.h"
#include "../src/Utils/FileHandler.h"

using namespace std;

void runAnalysisDemo(Analyzer &analyzer, Report &report)
{
    cout << "===================================================" << endl;
    cout << "      ANALISIS POLA PENGELUARAN HARIAN             " << endl;
    cout << "===================================================" << endl;

    // 1. Jalankan Analisis (Termasuk Sorting Data)
    cout << "[PROSES] Menjalankan Merge Sort dan Analisis Pola..." << endl;
    auto analysisResults = analyzer.runAnalysis();
    cout << "[SELESAI] Analisis data telah berhasil diselesaikan." << endl;

    // 2. Tampilkan Laporan
    cout << "\n===================================================" << endl;
    cout << "          L A P O R A N    H A S I L               " << endl;
    cout << "===================================================" << endl;
    report.displaySummary(analysisResults);

    // 3. Demonstrasi Pencarian (Interaktif)
    cout << "\n===================================================" << endl;
    cout << "          P E N C A R I A N    T R A N S A K S I   " << endl;
    cout << "===================================================" << endl;

    string targetDate;

    // Meminta input dari user dengan placeholder format
    cout << "Masukkan tanggal yang ingin Anda cari (Format: YYYY-MM-DD): ";
    // Menggunakan getline untuk memastikan input terbaca dengan baik
    getline(cin, targetDate);

    cout << "\n[PROSES] Mencari transaksi pada tanggal: " << targetDate << "..." << endl;

    // Pencarian dilakukan menggunakan Binary Search
    vector<Transaction> found = analyzer.searchByDate(targetDate);

    if (!found.empty())
    {
        cout << "[HASIL DITEMUKAN] Transaksi pada tanggal " << targetDate << " (" << found.size() << " transaksi):" << endl;
        for (const auto &t : found)
        {
            t.printDetails();
        }
    }
    else
    {
        cout << "[HASIL] Tidak ada transaksi ditemukan pada tanggal " << targetDate << "." << endl;
    }
}

int main()
{
    // Memuat Data
    FileHandler fileHandler;
    // Menggunakan data/transactions.txt
    vector<Transaction> transactions = fileHandler.loadData("data/transactions.txt");

    if (transactions.empty())
    {
        cerr << "[ERROR] Gagal memuat data transaksi. Pastikan file 'data/transactions.txt' ada dan tidak kosong." << endl;
        return 1;
    }
    cout << "[INFO] Berhasil memuat " << transactions.size() << " transaksi." << endl;

    // Inisialisasi dan Jalankan Program
    Analyzer analyzer(transactions);
    Report report;

    runAnalysisDemo(analyzer, report);

    return 0;
}