#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b028;

extern "C" float data_1050b02c;

extern "C" float data_1050b030;

extern "C" unsigned data_1050b034;

extern "C" const float data_101ad828;

extern "C" const float data_101ad82c;

extern "C" void fn_02b38560() {
    sentinel_record::initialize<&data_1050b028, &data_1050b02c, &data_1050b030, &data_1050b034,
                                &data_101ad828, &data_101ad82c>();
}
