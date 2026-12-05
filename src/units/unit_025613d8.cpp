#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0d0c;

extern "C" float data_104d0d10;

extern "C" float data_104d0d14;

extern "C" unsigned data_104d0d18;

extern "C" const float data_100e0008;

extern "C" const float data_100e000c;

extern "C" void fn_025613d8() {
    sentinel_record::initialize<&data_104d0d0c, &data_104d0d10, &data_104d0d14, &data_104d0d18,
                                &data_100e0008, &data_100e000c>();
}
