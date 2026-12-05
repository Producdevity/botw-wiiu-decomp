#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b0e8;

extern "C" float data_1050b0ec;

extern "C" float data_1050b0f0;

extern "C" unsigned data_1050b0f4;

extern "C" const float data_101ad8f8;

extern "C" const float data_101ad8fc;

extern "C" void fn_02b394c4() {
    sentinel_record::initialize<&data_1050b0e8, &data_1050b0ec, &data_1050b0f0, &data_1050b0f4,
                                &data_101ad8f8, &data_101ad8fc>();
}
