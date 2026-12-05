#include "botw/sentinel_record.h"

extern "C" unsigned data_104b6218;

extern "C" float data_104b621c;

extern "C" float data_104b6220;

extern "C" unsigned data_104b6224;

extern "C" const float data_1007dfa0;

extern "C" const float data_1007dfa4;

extern "C" void fn_0230024c() {
    sentinel_record::initialize<&data_104b6218, &data_104b621c, &data_104b6220, &data_104b6224,
                                &data_1007dfa0, &data_1007dfa4>();
}
