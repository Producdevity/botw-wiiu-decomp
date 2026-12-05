#include "botw/sentinel_record.h"

extern "C" unsigned data_104d6728;

extern "C" float data_104d672c;

extern "C" float data_104d6730;

extern "C" unsigned data_104d6734;

extern "C" const float data_100f66cc;

extern "C" const float data_100f66d0;

extern "C" void fn_0260d0bc() {
    sentinel_record::initialize<&data_104d6728, &data_104d672c, &data_104d6730, &data_104d6734,
                                &data_100f66cc, &data_100f66d0>();
}
