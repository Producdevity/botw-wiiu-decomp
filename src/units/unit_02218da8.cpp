#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad34c;

extern "C" float data_104ad350;

extern "C" float data_104ad354;

extern "C" unsigned data_104ad358;

extern "C" const float data_100576e4;

extern "C" const float data_100576e8;

extern "C" void fn_02218da8() {
    sentinel_record::initialize<&data_104ad34c, &data_104ad350, &data_104ad354, &data_104ad358,
                                &data_100576e4, &data_100576e8>();
}
