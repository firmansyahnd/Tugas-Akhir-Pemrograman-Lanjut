// src/Utils/FileHandler.h

#ifndef FILEHANDLER_H
#define FILEHANDLER_H

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "../Models/Transaction.h"

class FileHandler
{
public:
    // Format File: date,category,amount
    // Contoh: 2025-09-01,Makanan,50000.00
    std::vector<Transaction> loadData(const std::string &filename)
    {
        std::vector<Transaction> transactions;
        std::ifstream file(filename);
        std::string line;

        if (!file.is_open())
        {
            std::cerr << "[ERROR] Tidak dapat membuka file: " << filename << std::endl;
            return transactions;
        }

        while (std::getline(file, line))
        {
            std::stringstream ss(line);
            std::string segment;
            std::vector<std::string> parts;

            // Memisahkan baris berdasarkan koma
            while (std::getline(ss, segment, ','))
            {
                parts.push_back(segment);
            }

            if (parts.size() == 3)
            {
                try
                {
                    // C++11 std::stod (string to double)
                    double amount = std::stod(parts[2]);
                    transactions.emplace_back(parts[0], parts[1], amount);
                }
                catch (const std::exception &e)
                {
                    std::cerr << "[WARNING] Melewatkan baris data yang tidak valid: " << line << std::endl;
                }
            }
        }
        return transactions;
    }
};

#endif // FILEHANDLER_H