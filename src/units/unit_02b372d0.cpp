#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af48;

extern "C" float data_1050af4c;

extern "C" float data_1050af50;

extern "C" unsigned data_1050af54;

extern "C" const float data_101ad5d8;

extern "C" const float data_101ad5dc;

extern "C" void fn_02b372d0() {
    sentinel_record::initialize<&data_1050af48, &data_1050af4c, &data_1050af50, &data_1050af54,
                                &data_101ad5d8, &data_101ad5dc>();
}
