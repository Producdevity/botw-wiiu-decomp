#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0d1c;

extern "C" float data_104d0d20;

extern "C" float data_104d0d24;

extern "C" unsigned data_104d0d28;

extern "C" const float data_100e0040;

extern "C" const float data_100e0044;

extern "C" void fn_02561418() {
    sentinel_record::initialize<&data_104d0d1c, &data_104d0d20, &data_104d0d24, &data_104d0d28,
                                &data_100e0040, &data_100e0044>();
}
