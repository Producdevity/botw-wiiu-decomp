#include "botw/sentinel_record.h"

extern "C" unsigned data_104bff3c;

extern "C" float data_104bff40;

extern "C" float data_104bff44;

extern "C" unsigned data_104bff48;

extern "C" const float data_1009d050;

extern "C" const float data_1009d054;

extern "C" void fn_023ac2d4() {
    sentinel_record::initialize<&data_104bff3c, &data_104bff40, &data_104bff44, &data_104bff48,
                                &data_1009d050, &data_1009d054>();
}
