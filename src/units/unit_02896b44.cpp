#include "botw/sentinel_record.h"

extern "C" unsigned data_104ec334;

extern "C" float data_104ec338;

extern "C" float data_104ec33c;

extern "C" unsigned data_104ec340;

extern "C" const float data_10150dbc;

extern "C" const float data_10150dc0;

extern "C" void fn_02896b44() {
    sentinel_record::initialize<&data_104ec334, &data_104ec338, &data_104ec33c, &data_104ec340,
                                &data_10150dbc, &data_10150dc0>();
}
