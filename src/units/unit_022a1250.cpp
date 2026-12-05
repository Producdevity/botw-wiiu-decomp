#include "botw/sentinel_record.h"

extern "C" unsigned data_104b2c60;

extern "C" float data_104b2c64;

extern "C" float data_104b2c68;

extern "C" unsigned data_104b2c6c;

extern "C" const float data_10070800;

extern "C" const float data_10070804;

extern "C" void fn_022a1250() {
    sentinel_record::initialize<&data_104b2c60, &data_104b2c64, &data_104b2c68, &data_104b2c6c,
                                &data_10070800, &data_10070804>();
}
