#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b0c8;

extern "C" float data_1050b0cc;

extern "C" float data_1050b0d0;

extern "C" unsigned data_1050b0d4;

extern "C" const float data_101ad8e8;

extern "C" const float data_101ad8ec;

extern "C" void fn_02b39338() {
    sentinel_record::initialize<&data_1050b0c8, &data_1050b0cc, &data_1050b0d0, &data_1050b0d4,
                                &data_101ad8e8, &data_101ad8ec>();
}
