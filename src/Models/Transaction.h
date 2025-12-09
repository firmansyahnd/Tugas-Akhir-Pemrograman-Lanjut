// src/Models/Transaction.h

#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <iostream>
#include <string>
#include <iomanip>

class Transaction
{
private:
    std::string date;
    std::string category;
    double amount;

public:
    // Konstruktor
    Transaction(std::string d, std::string c, double a)
        : date(std::move(d)), category(std::move(c)), amount(a) {}

    // Getter
    const std::string &getDate() const { return date; }
    const std::string &getCategory() const { return category; }
    double getAmount() const { return amount; }

    // Metode untuk mencetak detail
    void printDetails() const
    {
        std::cout << "- [" << date << "] "
                  << std::setw(15) << std::left << category
                  << ": Rp " << std::fixed << std::setprecision(2) << amount << std::endl;
    }

    // Operator Overload untuk Sorting (Bandingkan berdasarkan Tanggal)
    // Digunakan oleh Merge Sort: A < B
    bool operator<(const Transaction &other) const
    {
        return date < other.date;
    }
};

#endif // TRANSACTION_H