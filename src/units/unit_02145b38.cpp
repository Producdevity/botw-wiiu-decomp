#include "botw/sentinel_record.h"

extern "C" unsigned data_104a1a5c;

extern "C" float data_104a1a60;

extern "C" float data_104a1a64;

extern "C" unsigned data_104a1a68;

extern "C" const float data_1002c73c;

extern "C" const float data_1002c740;

extern "C" void fn_02145b38() {
    sentinel_record::initialize<&data_104a1a5c, &data_104a1a60, &data_104a1a64, &data_104a1a68,
                                &data_1002c73c, &data_1002c740>();
}
