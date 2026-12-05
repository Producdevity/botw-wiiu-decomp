#include "botw/sentinel_record.h"

extern "C" unsigned data_104ac394;

extern "C" float data_104ac398;

extern "C" float data_104ac39c;

extern "C" unsigned data_104ac3a0;

extern "C" const float data_10052284;

extern "C" const float data_10052288;

extern "C" void fn_02203534() {
    sentinel_record::initialize<&data_104ac394, &data_104ac398, &data_104ac39c, &data_104ac3a0,
                                &data_10052284, &data_10052288>();
}
