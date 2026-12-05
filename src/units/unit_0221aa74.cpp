#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad558;

extern "C" float data_104ad55c;

extern "C" float data_104ad560;

extern "C" unsigned data_104ad564;

extern "C" const float data_100581c0;

extern "C" const float data_100581c4;

extern "C" void fn_0221aa74() {
    sentinel_record::initialize<&data_104ad558, &data_104ad55c, &data_104ad560, &data_104ad564,
                                &data_100581c0, &data_100581c4>();
}
