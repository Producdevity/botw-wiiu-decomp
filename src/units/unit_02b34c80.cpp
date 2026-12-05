#include "botw/sentinel_record.h"

extern "C" unsigned data_1050adec;

extern "C" float data_1050adf0;

extern "C" float data_1050adf4;

extern "C" unsigned data_1050adf8;

extern "C" const float data_101ad0f8;

extern "C" const float data_101ad0fc;

extern "C" void fn_02b34c80() {
    sentinel_record::initialize<&data_1050adec, &data_1050adf0, &data_1050adf4, &data_1050adf8,
                                &data_101ad0f8, &data_101ad0fc>();
}
