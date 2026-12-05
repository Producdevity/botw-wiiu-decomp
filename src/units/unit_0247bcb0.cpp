#include "botw/sentinel_record.h"

extern "C" unsigned data_104c9838;

extern "C" float data_104c983c;

extern "C" float data_104c9840;

extern "C" unsigned data_104c9844;

extern "C" const float data_100c05fc;

extern "C" const float data_100c0600;

extern "C" void fn_0247bcb0() {
    sentinel_record::initialize<&data_104c9838, &data_104c983c, &data_104c9840, &data_104c9844,
                                &data_100c05fc, &data_100c0600>();
}
