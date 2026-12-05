#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b0b8;

extern "C" float data_1050b0bc;

extern "C" float data_1050b0c0;

extern "C" unsigned data_1050b0c4;

extern "C" const float data_101ad8e0;

extern "C" const float data_101ad8e4;

extern "C" void fn_02b392f8() {
    sentinel_record::initialize<&data_1050b0b8, &data_1050b0bc, &data_1050b0c0, &data_1050b0c4,
                                &data_101ad8e0, &data_101ad8e4>();
}
