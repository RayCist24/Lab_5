#define _CRT_SECURE_NO_WARNINGS
#include "lab_work.h"

#include <cstring>
#include <fstream>
#include <iostream>
#include <limits>
#include <random>
#include <string>
#include <utility>
#include <vector>

const char LabWork::kTask1File[] = "task1_numbers.bin";
const char LabWork::kTask2File[] = "task2_numbers.bin";
const char LabWork::kTask4File[] = "task4_numbers.txt";
const char LabWork::kTask5File[] = "task5_numbers.txt";
const char LabWork::kTask6SourceFile[] = "task6_source.txt";
const char LabWork::kTask6ResultFile[] = "task6_result.txt";

namespace {
    constexpr int kTask1Count = 10;
    constexpr int kTask1Min = -10;
    constexpr int kTask1Max = 10;

    constexpr int kTask2Count = 15;
    constexpr int kTask2Min = -10;
    constexpr int kTask2Max = 10;

    constexpr int kTask4Count = 10;
    constexpr int kTask4Min = -10;
    constexpr int kTask4Max = 10;

    constexpr int kTask5Count = 10;
    constexpr int kTask5Min = -10;
    constexpr int kTask5Max = 10;

    constexpr int kTask5MinPerLine = 1;
    constexpr int kTask5MaxPerLine = 5;

    constexpr int kTask6LinesCount = 15;
    constexpr int kTask6MinLength = 5;
    constexpr int kTask6MaxLength = 40;
    constexpr int kTask6MinM = 1;
    constexpr int kTask6MaxM = 50;
}

void LabWork::Run() {
    int choice = 0;
    while (true) {
        std::cout << "\n===== Меню =====\n"
            << "1 - Задание 1\n"
            << "2 - Задание 2\n"
            << "3 - Задание 3\n"
            << "4 - Задание 4\n"
            << "5 - Задание 5\n"
            << "6 - Задание 6\n"
            << "0 - Выход\n"
            << "Выбор: ";
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Некорректный ввод. Повторите.\n";
            continue;
        }
        switch (choice) {
        case 1:
            Task1();
            break;
        case 2:
            Task2();
            break;
        case 3:
            Task3();
            break;
        case 4:
            Task4();
            break;
        case 5:
            Task5();
            break;
        case 6:
            Task6();
            break;
        case 0:
            std::cout << "Выход.\n";
            return;
        default:
            std::cout << "Нет такого пункта.\n";
        }
    }
}

int LabWork::ReadInt(const std::string& prompt, int min_value, int max_value) {
    int value = 0;
    while (true) {
        std::cout << prompt;
        if (!(std::cin >> value)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Ошибка: нужно целое число. Повторите.\n";
            continue;
        }
        if (value < min_value || value > max_value) {
            std::cout << "Ошибка: число должно быть в диапазоне ["
                << min_value << ", " << max_value << "]. Повторите.\n";
            continue;
        }
        return value;
    }
}

bool LabWork::FillBinaryFileWithInts(const std::string& file_name,
    int count, int min_value,
    int max_value) {
    std::ofstream out(file_name, std::ios::binary | std::ios::trunc);
    if (!out) {
        std::cout << "Ошибка: не удалось открыть файл для записи: "
            << file_name << "\n";
        return false;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(min_value, max_value);
    int value = 0;
    for (int i = 0; i < count; ++i) {
        value = dist(gen);
        out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }
    return static_cast<bool>(out);
}

void LabWork::PrintBinaryFileOfInts(const std::string& file_name) {
    std::ifstream in(file_name, std::ios::binary);
    if (!in) {
        std::cout << "Ошибка: не удалось открыть файл: " << file_name << "\n";
        return;
    }
    std::cout << "Содержимое файла " << file_name << ":\n";
    int value = 0;
    int index = 0;
    while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        std::cout << value;
        if (++index % 10 == 0) {
            std::cout << "\n";
        }
        else {
            std::cout << " ";
        }
    }
    if (index % 10 != 0) std::cout << "\n";
}

bool LabWork::FillTextFileWithInts(const std::string& file_name,
    int count, int min_value,
    int max_value) {
    std::ofstream out(file_name, std::ios::trunc);
    if (!out) {
        std::cout << "Ошибка: не удалось открыть файл для записи: "
            << file_name << "\n";
        return false;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(min_value, max_value);
    int value = 0;
    for (int i = 0; i < count; ++i) {
        value = dist(gen);
        out << value << "\n";
    }
    return static_cast<bool>(out);
}

void LabWork::PrintTextFileOfInts(const std::string& file_name) {
    std::ifstream in(file_name);
    if (!in) {
        std::cout << "Ошибка: не удалось открыть файл: " << file_name << "\n";
        return;
    }
    std::cout << "Содержимое файла " << file_name << ":\n";
    std::string line;
    while (std::getline(in, line)) {
        std::cout << line << "\n";
    }
}

bool LabWork::FillTextFileWithIntsMultiPerLine(const std::string& file_name,
    int count, int min_value,
    int max_value) {
    std::ofstream out(file_name, std::ios::trunc);
    if (!out) {
        std::cout << "Ошибка: не удалось открыть файл для записи: "
            << file_name << "\n";
        return false;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> value_dist(min_value, max_value);
    std::uniform_int_distribution<int> per_line_dist(kTask5MinPerLine,
        kTask5MaxPerLine);

    int written = 0;
    int per_line = 0;
    int value = 0;
    while (written < count) {
        per_line = per_line_dist(gen);
        if (per_line > count - written) {
            per_line = count - written;
        }
        for (int i = 0; i < per_line; ++i) {
            if (i > 0) out << " ";
            value = value_dist(gen);
            out << value;
        }
        out << "\n";
        written += per_line;
    }
    return static_cast<bool>(out);
}

bool LabWork::FillTextFileWithRandomLines(const std::string& file_name,
    int lines_count,
    int min_length, int max_length) {
    std::ofstream out(file_name, std::ios::trunc);
    if (!out) {
        std::cout << "Ошибка: не удалось открыть файл для записи: "
            << file_name << "\n";
        return false;
    }
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> length_dist(min_length, max_length);
    std::uniform_int_distribution<int> char_dist('a', 'z');

    int length = 0;
    for (int i = 0; i < lines_count; ++i) {
        length = length_dist(gen);
        for (int k = 0; k < length; ++k) {
            out << static_cast<char>(char_dist(gen));
        }
        out << "\n";
    }
    return static_cast<bool>(out);
}

namespace {

    void CopyToBuffer(char* dest, int size, const std::string& src) {
        std::strncpy(dest, src.c_str(), static_cast<size_t>(size) - 1);
        dest[size - 1] = '\0';
    }

}

bool LabWork::FillLuggageFile(const std::string& file_name, int count) {
    std::ofstream out(file_name, std::ios::binary | std::ios::trunc);
    if (!out) {
        std::cout << "Ошибка: не удалось открыть файл для записи: "
            << file_name << "\n";
        return false;
    }

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> items_dist(1, luggage::kMaxItems);
    std::uniform_int_distribution<int> weight_dist(luggage::kMinWeight,
        luggage::kMaxWeight);
    std::uniform_int_distribution<int> name_dist(0,
        luggage::kItemNamesCount - 1);

    for (int i = 0; i < count; ++i) {
        luggage::Passenger passenger{};
        CopyToBuffer(passenger.full_name, luggage::kNameLength,
            "Passenger_" + std::to_string(i + 1));
        passenger.items_count = items_dist(gen);
        for (int k = 0; k < passenger.items_count; ++k) {
            CopyToBuffer(passenger.items[k].name, luggage::kNameLength,
                luggage::kItemNames[name_dist(gen)]);
            passenger.items[k].weight = weight_dist(gen);
        }
        out.write(reinterpret_cast<const char*>(&passenger),
            sizeof(passenger));
    }
    return static_cast<bool>(out);
}

void LabWork::PrintLuggageFile(const std::string& file_name) {
    std::ifstream in(file_name, std::ios::binary);
    if (!in) {
        std::cout << "Ошибка: не удалось открыть файл: " << file_name << "\n";
        return;
    }
    std::cout << "Содержимое файла " << file_name << ":\n";
    luggage::Passenger passenger{};
    int index = 0;
    while (in.read(reinterpret_cast<char*>(&passenger), sizeof(passenger))) {
        ++index;
        std::cout << "  " << passenger.full_name << " — багаж ("
            << passenger.items_count << " ед.):\n";
        for (int k = 0; k < passenger.items_count; ++k) {
            std::cout << "    - " << passenger.items[k].name
                << ", масса: " << passenger.items[k].weight << " кг\n";
        }
    }
    if (index == 0) {
        std::cout << "  (файл пуст)\n";
    }
}

std::optional<long long> LabWork::ComputeProductOfOddNegatives(
    const std::string& file_name) {
    std::ifstream in(file_name, std::ios::binary);
    if (!in) return std::nullopt;

    long long product = 1;
    bool found = false;
    int value = 0;
    while (in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
        if (value < 0 && value % 2 != 0) {
            product *= value;
            found = true;
        }
    }
    if (!found) return std::nullopt;
    return product;
}

std::optional<LabWork::MatrixLoadResult> LabWork::LoadMatrixFromFile(
    const std::string& file_name, int n) {
    std::ifstream in(file_name, std::ios::binary);
    if (!in) return std::nullopt;

    MatrixLoadResult result;
    result.matrix.assign(n, std::vector<int>(n, 0));
    result.read_count = 0;
    result.has_leftover = false;

    int value = 0;
    bool file_exhausted = false;
    for (int i = 0; i < n && !file_exhausted; ++i) {
        for (int j = 0; j < n; ++j) {
            if (!in.read(reinterpret_cast<char*>(&value), sizeof(value))) {
                file_exhausted = true;
                break;
            }
            result.matrix[i][j] = value;
            ++result.read_count;
        }
    }
    if (result.read_count == n * n &&
        in.peek() != std::ifstream::traits_type::eof()) {
        result.has_leftover = true;
    }
    return result;
}

void LabWork::SwapMinMaxInColumns(std::vector<std::vector<int>>& matrix) {
    if (matrix.empty()) return;
    const int n = static_cast<int>(matrix.size());
    for (int col = 0; col < n; ++col) {
        int min_row = 0;
        int max_row = 0;
        for (int row = 1; row < n; ++row) {
            if (matrix[row][col] < matrix[min_row][col]) min_row = row;
            if (matrix[row][col] > matrix[max_row][col]) max_row = row;
        }
        if (min_row != max_row) {
            std::swap(matrix[min_row][col], matrix[max_row][col]);
        }
    }
}

std::optional<LabWork::LuggageStats> LabWork::AnalyzeLuggage(
    const std::string& file_name) {
    std::ifstream in(file_name, std::ios::binary);
    if (!in) return std::nullopt;

    int passengers_count = 0;
    long long total_items = 0;
    int more_than_two = 0;

    luggage::Passenger passenger{};
    while (in.read(reinterpret_cast<char*>(&passenger), sizeof(passenger))) {
        ++passengers_count;
        total_items += passenger.items_count;
        if (passenger.items_count > 2) {
            ++more_than_two;
        }
    }
    if (passengers_count == 0) return std::nullopt;

    LuggageStats stats;
    stats.passengers_count = passengers_count;
    stats.more_than_two = more_than_two;
    stats.average = static_cast<double>(total_items) / passengers_count;

    in.clear();
    in.seekg(0, std::ios::beg);
    int above_average = 0;
    while (in.read(reinterpret_cast<char*>(&passenger), sizeof(passenger))) {
        if (passenger.items_count > stats.average) {
            ++above_average;
        }
    }
    stats.above_average = above_average;
    return stats;
}

std::optional<long long> LabWork::ComputeSumOfSquares(
    const std::string& file_name) {
    std::ifstream in(file_name);
    if (!in) return std::nullopt;

    long long sum_of_squares = 0;
    int value = 0;
    while (in >> value) {
        sum_of_squares += static_cast<long long>(value) * value;
    }
    return sum_of_squares;
}

std::optional<long long> LabWork::ComputeProductOfElements(
    const std::string& file_name) {
    std::ifstream in(file_name);
    if (!in) return std::nullopt;

    long long product = 1;
    bool found = false;
    int value = 0;
    while (in >> value) {
        product *= value;
        found = true;
    }
    if (!found) return std::nullopt;
    return product;
}

int LabWork::CopyLinesOfLength(const std::string& source_file,
    const std::string& result_file, int m) {
    std::ifstream in(source_file);
    if (!in) return -1;

    int matched = 0;
    {
        std::ofstream out(result_file, std::ios::trunc);
        if (!out) return -1;

        std::string line;
        while (std::getline(in, line)) {
            if (static_cast<int>(line.size()) == m) {
                out << line << "\n";
                ++matched;
            }
        }
    }
    return matched;
}

void LabWork::Task1() {
    std::cout << "\n--- Задание 1 ---\n";
    if (!FillBinaryFileWithInts(kTask1File, kTask1Count, kTask1Min, kTask1Max)) {
        return;
    }
    PrintBinaryFileOfInts(kTask1File);

    auto product = ComputeProductOfOddNegatives(kTask1File);
    if (!product) {
        std::cout << "Требуемых элементов нет.\n";
        return;
    }
    std::cout << "Произведение нечётных отрицательных компонент: "
        << *product << "\n";
}

int LabWork::ReadSquareMatrixSize() {
    return ReadInt("Введите размер матрицы n (1.." +
        std::to_string(kMaxMatrixSize) + "): ",
        1, kMaxMatrixSize);
}

void LabWork::PrintMatrix(const std::vector<std::vector<int>>& matrix) {
    for (const auto& row : matrix) {
        for (int value : row) {
            std::cout << value << "\t";
        }
        std::cout << "\n";
    }
}

void LabWork::Task2() {
    std::cout << "\n--- Задание 2 ---\n";

    if (!FillBinaryFileWithInts(kTask2File, kTask2Count, kTask2Min, kTask2Max)) {
        return;
    }
    PrintBinaryFileOfInts(kTask2File);

    const int n = ReadSquareMatrixSize();

    auto load_result = LoadMatrixFromFile(kTask2File, n);
    if (!load_result) {
        std::cout << "Ошибка: не удалось открыть файл: " << kTask2File << "\n";
        return;
    }

    const int total_cells = n * n;
    if (load_result->read_count < total_cells) {
        std::cout << "Элементов файла недостаточно: заполнено "
            << load_result->read_count << " из " << total_cells
            << ", остальные — нули.\n";
    }
    else if (load_result->has_leftover) {
        std::cout << "В файле больше элементов, чем n*n — лишние проигнорированы.\n";
    }

    std::cout << "\nМатрица до обмена:\n";
    PrintMatrix(load_result->matrix);

    SwapMinMaxInColumns(load_result->matrix);

    std::cout << "\nМатрица после обмена:\n";
    PrintMatrix(load_result->matrix);
}

void LabWork::Task3() {
    std::cout << "\n--- Задание 3 ---\n";

    if (!FillLuggageFile(luggage::kTask3File, luggage::kPassengersCount)) {
        return;
    }
    PrintLuggageFile(luggage::kTask3File);

    auto stats = AnalyzeLuggage(luggage::kTask3File);
    if (!stats) {
        std::cout << "Файл не содержит пассажиров или не удалось его открыть.\n";
        return;
    }

    std::cout << "Среднее число единиц багажа: " << stats->average << "\n";
    std::cout << "Пассажиров с более чем 2 единицами багажа: "
        << stats->more_than_two << "\n";
    std::cout << "Пассажиров с числом единиц багажа выше среднего: "
        << stats->above_average << "\n";
}

void LabWork::Task4() {
    std::cout << "\n--- Задание 4 ---\n";

    if (!FillTextFileWithInts(kTask4File, kTask4Count, kTask4Min, kTask4Max)) {
        return;
    }
    PrintTextFileOfInts(kTask4File);

    auto sum = ComputeSumOfSquares(kTask4File);
    if (!sum) {
        std::cout << "Ошибка: не удалось открыть файл: " << kTask4File << "\n";
        return;
    }
    std::cout << "Сумма квадратов элементов: " << *sum << "\n";
}

void LabWork::Task5() {
    std::cout << "\n--- Задание 5 ---\n";

    if (!FillTextFileWithIntsMultiPerLine(kTask5File, kTask5Count, kTask5Min,
        kTask5Max)) {
        return;
    }
    PrintTextFileOfInts(kTask5File);

    auto product = ComputeProductOfElements(kTask5File);
    if (!product) {
        std::cout << "Файл пуст или не удалось его открыть.\n";
        return;
    }
    std::cout << "Произведение элементов: " << *product << "\n";
}

void LabWork::Task6() {
    std::cout << "\n--- Задание 6 ---\n";

    if (!FillTextFileWithRandomLines(kTask6SourceFile, kTask6LinesCount,
        kTask6MinLength, kTask6MaxLength)) {
        return;
    }
    std::cout << "Исходный файл " << kTask6SourceFile << ":\n";
    PrintTextFileOfInts(kTask6SourceFile);

    const int m = ReadInt("Введите длину строки m (" +
        std::to_string(kTask6MinM) + ".." +
        std::to_string(kTask6MaxM) + "): ",
        kTask6MinM, kTask6MaxM);

    const int matched = CopyLinesOfLength(kTask6SourceFile, kTask6ResultFile, m);
    if (matched < 0) {
        std::cout << "Ошибка: не удалось открыть файл.\n";
        return;
    }
    if (matched == 0) {
        std::cout << "Строк длины " << m << " нет.\n";
        return;
    }
    std::cout << "Найдено строк длины " << m << ": " << matched << "\n";
    std::cout << "Результирующий файл " << kTask6ResultFile << ":\n";
    PrintTextFileOfInts(kTask6ResultFile);
}
