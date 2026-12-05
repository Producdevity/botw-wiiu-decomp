#include "botw/sentinel_record.h"

extern "C" unsigned data_104d24e4;

extern "C" float data_104d24e8;

extern "C" float data_104d24ec;

extern "C" unsigned data_104d24f0;

extern "C" const float data_100e5b10;

extern "C" const float data_100e5b14;

extern "C" void fn_025876cc() {
    sentinel_record::initialize<&data_104d24e4, &data_104d24e8, &data_104d24ec, &data_104d24f0,
                                &data_100e5b10, &data_100e5b14>();
}
