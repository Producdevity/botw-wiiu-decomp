#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad3d8;

extern "C" float data_104ad3dc;

extern "C" float data_104ad3e0;

extern "C" unsigned data_104ad3e4;

extern "C" const float data_10057e7c;

extern "C" const float data_10057e80;

extern "C" void fn_0221a1fc() {
    sentinel_record::initialize<&data_104ad3d8, &data_104ad3dc, &data_104ad3e0, &data_104ad3e4,
                                &data_10057e7c, &data_10057e80>();
}
