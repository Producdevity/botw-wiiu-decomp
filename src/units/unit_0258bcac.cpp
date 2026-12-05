#include "botw/sentinel_record.h"

extern "C" unsigned data_104d2a94;

extern "C" float data_104d2a98;

extern "C" float data_104d2a9c;

extern "C" unsigned data_104d2aa0;

extern "C" const float data_100e6d68;

extern "C" const float data_100e6d6c;

extern "C" void fn_0258bcac() {
    sentinel_record::initialize<&data_104d2a94, &data_104d2a98, &data_104d2a9c, &data_104d2aa0,
                                &data_100e6d68, &data_100e6d6c>();
}
