#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0cec;

extern "C" float data_104d0cf0;

extern "C" float data_104d0cf4;

extern "C" unsigned data_104d0cf8;

extern "C" const float data_100dff98;

extern "C" const float data_100dff9c;

extern "C" void fn_02561358() {
    sentinel_record::initialize<&data_104d0cec, &data_104d0cf0, &data_104d0cf4, &data_104d0cf8,
                                &data_100dff98, &data_100dff9c>();
}
