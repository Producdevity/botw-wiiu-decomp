#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b088;

extern "C" float data_1050b08c;

extern "C" float data_1050b090;

extern "C" unsigned data_1050b094;

extern "C" const float data_101ad8c8;

extern "C" const float data_101ad8cc;

extern "C" void fn_02b39238() {
    sentinel_record::initialize<&data_1050b088, &data_1050b08c, &data_1050b090, &data_1050b094,
                                &data_101ad8c8, &data_101ad8cc>();
}
