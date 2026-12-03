#ifndef LAB_WORK_H_
#define LAB_WORK_H_

#include <optional>
#include <string>
#include <vector>

#include "luggage.h"

class LabWork {
public:
    static void Run();

    static void Task1();

    static void Task2();

    static void Task3();

    static void Task4();

    static void Task5();

    static void Task6();

private:
    struct MatrixLoadResult {
        std::vector<std::vector<int>> matrix;
        int read_count;
        bool has_leftover;
    };

    struct LuggageStats {
        int passengers_count;
        int more_than_two;
        double average;
        int above_average;
    };


    static std::optional<long long> ComputeProductOfOddNegatives(
        const std::string& file_name);

    static std::optional<MatrixLoadResult> LoadMatrixFromFile(
        const std::string& file_name, int n);

    static void SwapMinMaxInColumns(std::vector<std::vector<int>>& matrix);

    static std::optional<LuggageStats> AnalyzeLuggage(
        const std::string& file_name);

    static std::optional<long long> ComputeSumOfSquares(
        const std::string& file_name);

    static std::optional<long long> ComputeProductOfElements(
        const std::string& file_name);

    static int CopyLinesOfLength(const std::string& source_file,
        const std::string& result_file, int m);

    static bool FillBinaryFileWithInts(const std::string& file_name,
        int count, int min_value,
        int max_value);
    static void PrintBinaryFileOfInts(const std::string& file_name);
    static bool FillTextFileWithInts(const std::string& file_name,
        int count, int min_value,
        int max_value);
    static void PrintTextFileOfInts(const std::string& file_name);
    static bool FillTextFileWithIntsMultiPerLine(const std::string& file_name,
        int count, int min_value,
        int max_value);
    static bool FillTextFileWithRandomLines(const std::string& file_name,
        int lines_count,
        int min_length, int max_length);
    static int ReadInt(const std::string& prompt, int min_value,
        int max_value);
    static int ReadSquareMatrixSize();
    static void PrintMatrix(const std::vector<std::vector<int>>& matrix);
    static bool FillLuggageFile(const std::string& file_name, int count);
    static void PrintLuggageFile(const std::string& file_name);

    static const char kTask1File[];
    static const char kTask2File[];
    static const char kTask4File[];
    static const char kTask5File[];
    static const char kTask6SourceFile[];
    static const char kTask6ResultFile[];

    static constexpr int kMaxMatrixSize = 10;
};

#endif
