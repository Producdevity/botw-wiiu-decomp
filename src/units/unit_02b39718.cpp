#include "botw/sentinel_record.h"

extern "C" unsigned data_1050b0f8;

extern "C" float data_1050b0fc;

extern "C" float data_1050b100;

extern "C" unsigned data_1050b104;

extern "C" const float data_101ad930;

extern "C" const float data_101ad934;

extern "C" void fn_02b39718() {
    sentinel_record::initialize<&data_1050b0f8, &data_1050b0fc, &data_1050b100, &data_1050b104,
                                &data_101ad930, &data_101ad934>();
}
