#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad728;

extern "C" float data_104ad72c;

extern "C" float data_104ad730;

extern "C" unsigned data_104ad734;

extern "C" const float data_10058914;

extern "C" const float data_10058918;

extern "C" void fn_0221c4f4() {
    sentinel_record::initialize<&data_104ad728, &data_104ad72c, &data_104ad730, &data_104ad734,
                                &data_10058914, &data_10058918>();
}
