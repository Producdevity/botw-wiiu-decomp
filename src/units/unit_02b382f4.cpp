#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b018;

extern "C" float data_1050b01c;

extern "C" float data_1050b020;

extern "C" unsigned data_1050b024;

extern "C" const float data_101ad7e0;

extern "C" const float data_101ad7e4;

extern "C" void fn_02b382f4() {
    sentinel_record::initialize<&data_1050b018, &data_1050b01c, &data_1050b020, &data_1050b024,
                                &data_101ad7e0, &data_101ad7e4>();
}
