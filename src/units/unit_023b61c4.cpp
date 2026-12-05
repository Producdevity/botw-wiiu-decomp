#include "botw/sentinel_record.h"

extern "C" unsigned data_104c094c;

extern "C" float data_104c0950;

extern "C" float data_104c0954;

extern "C" unsigned data_104c0958;

extern "C" const float data_1009ea5c;

extern "C" const float data_1009ea60;

extern "C" void fn_023b61c4() {
    sentinel_record::initialize<&data_104c094c, &data_104c0950, &data_104c0954, &data_104c0958,
                                &data_1009ea5c, &data_1009ea60>();
}
