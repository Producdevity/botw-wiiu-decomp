#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b008;

extern "C" float data_1050b00c;

extern "C" float data_1050b010;

extern "C" unsigned data_1050b014;

extern "C" const float data_101ad7b8;

extern "C" const float data_101ad7bc;

extern "C" void fn_02b381d0() {
    sentinel_record::initialize<&data_1050b008, &data_1050b00c, &data_1050b010, &data_1050b014,
                                &data_101ad7b8, &data_101ad7bc>();
}
