#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad28;

extern "C" float data_1050ad2c;

extern "C" float data_1050ad30;

extern "C" unsigned data_1050ad34;

extern "C" const float data_101ace98;

extern "C" const float data_101ace9c;

extern "C" void fn_02b33814() {
    sentinel_record::initialize<&data_1050ad28, &data_1050ad2c, &data_1050ad30, &data_1050ad34,
                                &data_101ace98, &data_101ace9c>();
}
