#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad68;

extern "C" float data_1050ad6c;

extern "C" float data_1050ad70;

extern "C" unsigned data_1050ad74;

extern "C" const float data_101acf58;

extern "C" const float data_101acf5c;

extern "C" void fn_02b33f80() {
    sentinel_record::initialize<&data_1050ad68, &data_1050ad6c, &data_1050ad70, &data_1050ad74,
                                &data_101acf58, &data_101acf5c>();
}
