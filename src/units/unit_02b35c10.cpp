#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ae30;

extern "C" float data_1050ae34;

extern "C" float data_1050ae38;

extern "C" unsigned data_1050ae3c;

extern "C" const float data_101ad350;

extern "C" const float data_101ad354;

extern "C" void fn_02b35c10() {
    sentinel_record::initialize<&data_1050ae30, &data_1050ae34, &data_1050ae38, &data_1050ae3c,
                                &data_101ad350, &data_101ad354>();
}
