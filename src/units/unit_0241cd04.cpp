#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6098;

extern "C" float data_104c609c;

extern "C" float data_104c60a0;

extern "C" unsigned data_104c60a4;

extern "C" const float data_100af920;

extern "C" const float data_100af924;

extern "C" void fn_0241cd04() {
    sentinel_record::initialize<&data_104c6098, &data_104c609c, &data_104c60a0, &data_104c60a4,
                                &data_100af920, &data_100af924>();
}
