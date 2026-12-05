#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b0a8;

extern "C" float data_1050b0ac;

extern "C" float data_1050b0b0;

extern "C" unsigned data_1050b0b4;

extern "C" const float data_101ad8d8;

extern "C" const float data_101ad8dc;

extern "C" void fn_02b392b8() {
    sentinel_record::initialize<&data_1050b0a8, &data_1050b0ac, &data_1050b0b0, &data_1050b0b4,
                                &data_101ad8d8, &data_101ad8dc>();
}
