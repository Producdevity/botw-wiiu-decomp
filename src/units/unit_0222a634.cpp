#include "botw/sentinel_record.h"

extern "C" unsigned data_104ae42c;

extern "C" float data_104ae430;

extern "C" float data_104ae434;

extern "C" unsigned data_104ae438;

extern "C" const float data_1005c0a0;

extern "C" const float data_1005c0a4;

extern "C" void fn_0222a634() {
    sentinel_record::initialize<&data_104ae42c, &data_104ae430, &data_104ae434, &data_104ae438,
                                &data_1005c0a0, &data_1005c0a4>();
}
