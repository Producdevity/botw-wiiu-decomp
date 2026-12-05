#include "botw/sentinel_record.h"

extern "C" unsigned data_104bb2ac;

extern "C" float data_104bb2b0;

extern "C" float data_104bb2b4;

extern "C" unsigned data_104bb2b8;

extern "C" const float data_1008d4a8;

extern "C" const float data_1008d4ac;

extern "C" void fn_02355fe8() {
    sentinel_record::initialize<&data_104bb2ac, &data_104bb2b0, &data_104bb2b4, &data_104bb2b8,
                                &data_1008d4a8, &data_1008d4ac>();
}
