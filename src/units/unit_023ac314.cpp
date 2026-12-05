#include "botw/sentinel_record.h"

extern "C" unsigned data_104bff4c;

extern "C" float data_104bff50;

extern "C" float data_104bff54;

extern "C" unsigned data_104bff58;

extern "C" const float data_1009d088;

extern "C" const float data_1009d08c;

extern "C" void fn_023ac314() {
    sentinel_record::initialize<&data_104bff4c, &data_104bff50, &data_104bff54, &data_104bff58,
                                &data_1009d088, &data_1009d08c>();
}
