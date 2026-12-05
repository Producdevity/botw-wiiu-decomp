#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad35c;

extern "C" float data_104ad360;

extern "C" float data_104ad364;

extern "C" unsigned data_104ad368;

extern "C" const float data_10057750;

extern "C" const float data_10057754;

extern "C" void fn_02218de8() {
    sentinel_record::initialize<&data_104ad35c, &data_104ad360, &data_104ad364, &data_104ad368,
                                &data_10057750, &data_10057754>();
}
