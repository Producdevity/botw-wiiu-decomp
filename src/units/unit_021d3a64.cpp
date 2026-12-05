#include "botw/sentinel_record.h"

extern "C" unsigned data_104aa098;

extern "C" float data_104aa09c;

extern "C" float data_104aa0a0;

extern "C" unsigned data_104aa0a4;

extern "C" const float data_10046b54;

extern "C" const float data_10046b58;

extern "C" void fn_021d3a64() {
    sentinel_record::initialize<&data_104aa098, &data_104aa09c, &data_104aa0a0, &data_104aa0a4,
                                &data_10046b54, &data_10046b58>();
}
