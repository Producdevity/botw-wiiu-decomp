#include "botw/sentinel_record.h"

extern "C" unsigned data_104c60e8;

extern "C" float data_104c60ec;

extern "C" float data_104c60f0;

extern "C" unsigned data_104c60f4;

extern "C" const float data_100afac0;

extern "C" const float data_100afac4;

extern "C" void fn_0241d008() {
    sentinel_record::initialize<&data_104c60e8, &data_104c60ec, &data_104c60f0, &data_104c60f4,
                                &data_100afac0, &data_100afac4>();
}
