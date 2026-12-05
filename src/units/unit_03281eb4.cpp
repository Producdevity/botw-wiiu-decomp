#include "botw/sentinel_record.h"

extern "C" unsigned data_1054cb20;

extern "C" float data_1054cb24;

extern "C" float data_1054cb28;

extern "C" unsigned data_1054cb2c;

extern "C" const float data_1029f800;

extern "C" const float data_1029f804;

extern "C" void fn_03281eb4() {
    sentinel_record::initialize<&data_1054cb20, &data_1054cb24, &data_1054cb28, &data_1054cb2c,
                                &data_1029f800, &data_1029f804>();
}
