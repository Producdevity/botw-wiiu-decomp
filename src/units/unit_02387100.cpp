#include "botw/sentinel_record.h"

extern "C" unsigned data_104bd7e0;

extern "C" float data_104bd7e4;

extern "C" float data_104bd7e8;

extern "C" unsigned data_104bd7ec;

extern "C" const float data_1009575c;

extern "C" const float data_10095760;

extern "C" void fn_02387100() {
    sentinel_record::initialize<&data_104bd7e0, &data_104bd7e4, &data_104bd7e8, &data_104bd7ec,
                                &data_1009575c, &data_10095760>();
}
