#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af28;

extern "C" float data_1050af2c;

extern "C" float data_1050af30;

extern "C" unsigned data_1050af34;

extern "C" const float data_101ad588;

extern "C" const float data_101ad58c;

extern "C" void fn_02b37024() {
    sentinel_record::initialize<&data_1050af28, &data_1050af2c, &data_1050af30, &data_1050af34,
                                &data_101ad588, &data_101ad58c>();
}
