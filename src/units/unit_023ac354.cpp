#include "botw/sentinel_record.h"

extern "C" unsigned data_104bff5c;

extern "C" float data_104bff60;

extern "C" float data_104bff64;

extern "C" unsigned data_104bff68;

extern "C" const float data_1009d0c0;

extern "C" const float data_1009d0c4;

extern "C" void fn_023ac354() {
    sentinel_record::initialize<&data_104bff5c, &data_104bff60, &data_104bff64, &data_104bff68,
                                &data_1009d0c0, &data_1009d0c4>();
}
