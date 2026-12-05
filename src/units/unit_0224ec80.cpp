#include "botw/sentinel_record.h"

extern "C" unsigned data_104af93c;

extern "C" float data_104af940;

extern "C" float data_104af944;

extern "C" unsigned data_104af948;

extern "C" const float data_1006160c;

extern "C" const float data_10061610;

extern "C" void fn_0224ec80() {
    sentinel_record::initialize<&data_104af93c, &data_104af940, &data_104af944, &data_104af948,
                                &data_1006160c, &data_10061610>();
}
