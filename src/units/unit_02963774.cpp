#include "botw/sentinel_record.h"

extern "C" unsigned data_104f3384;

extern "C" float data_104f3388;

extern "C" float data_104f338c;

extern "C" unsigned data_104f3390;

extern "C" const float data_1016ed68;

extern "C" const float data_1016ed6c;

extern "C" void fn_02963774() {
    sentinel_record::initialize<&data_104f3384, &data_104f3388, &data_104f338c, &data_104f3390,
                                &data_1016ed68, &data_1016ed6c>();
}
