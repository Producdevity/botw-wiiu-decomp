#include "botw/sentinel_record.h"

extern "C" unsigned data_104bff2c;

extern "C" float data_104bff30;

extern "C" float data_104bff34;

extern "C" unsigned data_104bff38;

extern "C" const float data_1009d018;

extern "C" const float data_1009d01c;

extern "C" void fn_023ac294() {
    sentinel_record::initialize<&data_104bff2c, &data_104bff30, &data_104bff34, &data_104bff38,
                                &data_1009d018, &data_1009d01c>();
}
