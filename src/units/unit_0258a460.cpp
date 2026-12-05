#include "botw/sentinel_record.h"

extern "C" unsigned data_104d2a34;

extern "C" float data_104d2a38;

extern "C" float data_104d2a3c;

extern "C" unsigned data_104d2a40;

extern "C" const float data_100e66b0;

extern "C" const float data_100e66b4;

extern "C" void fn_0258a460() {
    sentinel_record::initialize<&data_104d2a34, &data_104d2a38, &data_104d2a3c, &data_104d2a40,
                                &data_100e66b0, &data_100e66b4>();
}
