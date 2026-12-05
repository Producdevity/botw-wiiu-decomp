#include "botw/sentinel_record.h"

extern "C" unsigned data_104e9424;

extern "C" float data_104e9428;

extern "C" float data_104e942c;

extern "C" unsigned data_104e9430;

extern "C" const float data_10144284;

extern "C" const float data_10144288;

extern "C" void fn_02845fe4() {
    sentinel_record::initialize<&data_104e9424, &data_104e9428, &data_104e942c, &data_104e9430,
                                &data_10144284, &data_10144288>();
}
