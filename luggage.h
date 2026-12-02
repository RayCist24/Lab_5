#ifndef LUGGAGE_H_
#define LUGGAGE_H_

#include <string>

namespace luggage {

    constexpr int kNameLength = 32;

    constexpr int kMaxItems = 10;

    constexpr int kPassengersCount = 10;

    constexpr const char* kItemNames[] = { "Чемодан", "Сумка", "Коробка",
                                          "Рюкзак" };
    constexpr int kItemNamesCount =
        sizeof(kItemNames) / sizeof(kItemNames[0]);

    constexpr int kMinWeight = 1;
    constexpr int kMaxWeight = 30;

    struct LuggageItem {
        char name[kNameLength];
        int weight;
    };

    struct Passenger {
        char full_name[kNameLength];
        int items_count;
        LuggageItem items[kMaxItems];
    };

    constexpr const char* kTask3File = "task3_luggage.bin";

}

#endif