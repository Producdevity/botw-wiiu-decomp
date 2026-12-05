#include "botw/sentinel_record.h"

extern "C" unsigned data_104ebcf0;

extern "C" float data_104ebcf4;

extern "C" float data_104ebcf8;

extern "C" unsigned data_104ebcfc;

extern "C" const float data_1014e7f0;

extern "C" const float data_1014e7f4;

extern "C" void fn_0288c68c() {
    sentinel_record::initialize<&data_104ebcf0, &data_104ebcf4, &data_104ebcf8, &data_104ebcfc,
                                &data_1014e7f0, &data_1014e7f4>();
}
