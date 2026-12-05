#include "botw/sentinel_record.h"

extern "C" unsigned data_104cc0f8;

extern "C" float data_104cc0fc;

extern "C" float data_104cc100;

extern "C" unsigned data_104cc104;

extern "C" const float data_100cb810;

extern "C" const float data_100cb814;

extern "C" void fn_024df298() {
    sentinel_record::initialize<&data_104cc0f8, &data_104cc0fc, &data_104cc100, &data_104cc104,
                                &data_100cb810, &data_100cb814>();
}
