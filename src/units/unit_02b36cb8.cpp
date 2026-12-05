#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af08;

extern "C" float data_1050af0c;

extern "C" float data_1050af10;

extern "C" unsigned data_1050af14;

extern "C" const float data_101ad538;

extern "C" const float data_101ad53c;

extern "C" void fn_02b36cb8() {
    sentinel_record::initialize<&data_1050af08, &data_1050af0c, &data_1050af10, &data_1050af14,
                                &data_101ad538, &data_101ad53c>();
}
