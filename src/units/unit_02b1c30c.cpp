#include "botw/sentinel_record.h"

extern "C" unsigned data_1050a334;

extern "C" float data_1050a338;

extern "C" float data_1050a33c;

extern "C" unsigned data_1050a340;

extern "C" const float data_101abcac;

extern "C" const float data_101abcb0;

extern "C" void fn_02b1c30c() {
    sentinel_record::initialize<&data_1050a334, &data_1050a338, &data_1050a33c, &data_1050a340,
                                &data_101abcac, &data_101abcb0>();
}
