#include "botw/sentinel_record.h"

extern "C" unsigned data_104f250c;

extern "C" float data_104f2510;

extern "C" float data_104f2514;

extern "C" unsigned data_104f2518;

extern "C" const float data_1016a3fc;

extern "C" const float data_1016a400;

extern "C" void fn_02934c4c() {
    sentinel_record::initialize<&data_104f250c, &data_104f2510, &data_104f2514, &data_104f2518,
                                &data_1016a3fc, &data_1016a400>();
}
