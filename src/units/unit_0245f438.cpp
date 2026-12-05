#include "botw/sentinel_record.h"

extern "C" unsigned data_104c8bd8;

extern "C" float data_104c8bdc;

extern "C" float data_104c8be0;

extern "C" unsigned data_104c8be4;

extern "C" const float data_100bb8c0;

extern "C" const float data_100bb8c4;

extern "C" void fn_0245f438() {
    sentinel_record::initialize<&data_104c8bd8, &data_104c8bdc, &data_104c8be0, &data_104c8be4,
                                &data_100bb8c0, &data_100bb8c4>();
}
