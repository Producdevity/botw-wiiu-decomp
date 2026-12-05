#include "botw/sentinel_record.h"

extern "C" unsigned data_1050afa8;

extern "C" float data_1050afac;

extern "C" float data_1050afb0;

extern "C" unsigned data_1050afb4;

extern "C" const float data_101ad708;

extern "C" const float data_101ad70c;

extern "C" void fn_02b37c9c() {
    sentinel_record::initialize<&data_1050afa8, &data_1050afac, &data_1050afb0, &data_1050afb4,
                                &data_101ad708, &data_101ad70c>();
}
