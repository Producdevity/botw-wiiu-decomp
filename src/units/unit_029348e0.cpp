#include "botw/sentinel_record.h"

extern "C" unsigned data_104f24a4;

extern "C" float data_104f24a8;

extern "C" float data_104f24ac;

extern "C" unsigned data_104f24b0;

extern "C" const float data_1016a214;

extern "C" const float data_1016a218;

extern "C" void fn_029348e0() {
    sentinel_record::initialize<&data_104f24a4, &data_104f24a8, &data_104f24ac, &data_104f24b0,
                                &data_1016a214, &data_1016a218>();
}
