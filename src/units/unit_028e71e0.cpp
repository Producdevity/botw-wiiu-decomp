#include "botw/sentinel_record.h"

extern "C" unsigned data_104ef13c;

extern "C" float data_104ef140;

extern "C" float data_104ef144;

extern "C" unsigned data_104ef148;

extern "C" const float data_1015b97c;

extern "C" const float data_1015b980;

extern "C" void fn_028e71e0() {
    sentinel_record::initialize<&data_104ef13c, &data_104ef140, &data_104ef144, &data_104ef148,
                                &data_1015b97c, &data_1015b980>();
}
