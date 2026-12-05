#include "botw/sentinel_record.h"

extern "C" unsigned data_104b6044;

extern "C" float data_104b6048;

extern "C" float data_104b604c;

extern "C" unsigned data_104b6050;

extern "C" const float data_1007c7d4;

extern "C" const float data_1007c7d8;

extern "C" void fn_022f7548() {
    sentinel_record::initialize<&data_104b6044, &data_104b6048, &data_104b604c, &data_104b6050,
                                &data_1007c7d4, &data_1007c7d8>();
}
