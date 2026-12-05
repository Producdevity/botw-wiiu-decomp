#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad8cc;

extern "C" float data_104ad8d0;

extern "C" float data_104ad8d4;

extern "C" unsigned data_104ad8d8;

extern "C" const float data_10058f0c;

extern "C" const float data_10058f10;

extern "C" void fn_0221d8e8() {
    sentinel_record::initialize<&data_104ad8cc, &data_104ad8d0, &data_104ad8d4, &data_104ad8d8,
                                &data_10058f0c, &data_10058f10>();
}
