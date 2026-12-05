#include "botw/sentinel_record.h"

extern "C" unsigned data_104e3060;

extern "C" float data_104e3064;

extern "C" float data_104e3068;

extern "C" unsigned data_104e306c;

extern "C" const float data_10126cc0;

extern "C" const float data_10126cc4;

extern "C" void fn_02760be4() {
    sentinel_record::initialize<&data_104e3060, &data_104e3064, &data_104e3068, &data_104e306c,
                                &data_10126cc0, &data_10126cc4>();
}
