#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0ca8;

extern "C" float data_104d0cac;

extern "C" float data_104d0cb0;

extern "C" unsigned data_104d0cb4;

extern "C" const float data_100df9ec;

extern "C" const float data_100df9f0;

extern "C" void fn_0255f80c() {
    sentinel_record::initialize<&data_104d0ca8, &data_104d0cac, &data_104d0cb0, &data_104d0cb4,
                                &data_100df9ec, &data_100df9f0>();
}
