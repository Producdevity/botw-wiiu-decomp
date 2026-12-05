#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b098;

extern "C" float data_1050b09c;

extern "C" float data_1050b0a0;

extern "C" unsigned data_1050b0a4;

extern "C" const float data_101ad8d0;

extern "C" const float data_101ad8d4;

extern "C" void fn_02b39278() {
    sentinel_record::initialize<&data_1050b098, &data_1050b09c, &data_1050b0a0, &data_1050b0a4,
                                &data_101ad8d0, &data_101ad8d4>();
}
