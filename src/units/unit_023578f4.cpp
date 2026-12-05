#include "botw/sentinel_record.h"

extern "C" unsigned data_104bb43c;

extern "C" float data_104bb440;

extern "C" float data_104bb444;

extern "C" unsigned data_104bb448;

extern "C" const float data_1008daa0;

extern "C" const float data_1008daa4;

extern "C" void fn_023578f4() {
    sentinel_record::initialize<&data_104bb43c, &data_104bb440, &data_104bb444, &data_104bb448,
                                &data_1008daa0, &data_1008daa4>();
}
