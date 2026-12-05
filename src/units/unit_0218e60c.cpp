#include "botw/sentinel_record.h"

extern "C" unsigned data_104a67b4;

extern "C" float data_104a67b8;

extern "C" float data_104a67bc;

extern "C" unsigned data_104a67c0;

extern "C" const float data_1003a9b0;

extern "C" const float data_1003a9b4;

extern "C" void fn_0218e60c() {
    sentinel_record::initialize<&data_104a67b4, &data_104a67b8, &data_104a67bc, &data_104a67c0,
                                &data_1003a9b0, &data_1003a9b4>();
}
