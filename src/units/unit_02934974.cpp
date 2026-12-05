#include "botw/sentinel_record.h"

extern "C" unsigned data_104f24c8;

extern "C" float data_104f24cc;

extern "C" float data_104f24d0;

extern "C" unsigned data_104f24d4;

extern "C" const float data_1016a284;

extern "C" const float data_1016a288;

extern "C" void fn_02934974() {
    sentinel_record::initialize<&data_104f24c8, &data_104f24cc, &data_104f24d0, &data_104f24d4,
                                &data_1016a284, &data_1016a288>();
}
