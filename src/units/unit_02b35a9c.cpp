#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ae20;

extern "C" float data_1050ae24;

extern "C" float data_1050ae28;

extern "C" unsigned data_1050ae2c;

extern "C" const float data_101ad348;

extern "C" const float data_101ad34c;

extern "C" void fn_02b35a9c() {
    sentinel_record::initialize<&data_1050ae20, &data_1050ae24, &data_1050ae28, &data_1050ae2c,
                                &data_101ad348, &data_101ad34c>();
}
