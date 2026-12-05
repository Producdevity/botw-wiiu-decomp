#include "botw/sentinel_record.h"

extern "C" unsigned data_104b6238;

extern "C" float data_104b623c;

extern "C" float data_104b6240;

extern "C" unsigned data_104b6244;

extern "C" const float data_1007e168;

extern "C" const float data_1007e16c;

extern "C" void fn_023006b8() {
    sentinel_record::initialize<&data_104b6238, &data_104b623c, &data_104b6240, &data_104b6244,
                                &data_1007e168, &data_1007e16c>();
}
