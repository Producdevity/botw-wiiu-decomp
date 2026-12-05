#include "botw/sentinel_record.h"

extern "C" unsigned data_104d1940;

extern "C" float data_104d1944;

extern "C" float data_104d1948;

extern "C" unsigned data_104d194c;

extern "C" const float data_100e2be4;

extern "C" const float data_100e2be8;

extern "C" void fn_0256f758() {
    sentinel_record::initialize<&data_104d1940, &data_104d1944, &data_104d1948, &data_104d194c,
                                &data_100e2be4, &data_100e2be8>();
}
