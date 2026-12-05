#include "botw/sentinel_record.h"

extern "C" unsigned data_104fa2f8;

extern "C" float data_104fa2fc;

extern "C" float data_104fa300;

extern "C" unsigned data_104fa304;

extern "C" const float data_1018205c;

extern "C" const float data_10182060;

extern "C" void fn_029d9634() {
    sentinel_record::initialize<&data_104fa2f8, &data_104fa2fc, &data_104fa300, &data_104fa304,
                                &data_1018205c, &data_10182060>();
}
