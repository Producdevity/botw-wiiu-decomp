#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad38;

extern "C" float data_1050ad3c;

extern "C" float data_1050ad40;

extern "C" unsigned data_1050ad44;

extern "C" const float data_101acec0;

extern "C" const float data_101acec4;

extern "C" void fn_02b339d8() {
    sentinel_record::initialize<&data_1050ad38, &data_1050ad3c, &data_1050ad40, &data_1050ad44,
                                &data_101acec0, &data_101acec4>();
}
