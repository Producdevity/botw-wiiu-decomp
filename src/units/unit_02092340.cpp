#include "botw/sentinel_record.h"

extern "C" unsigned data_1049cb94;

extern "C" float data_1049cb98;

extern "C" float data_1049cb9c;

extern "C" unsigned data_1049cba0;

extern "C" const float data_100121e8;

extern "C" const float data_100121ec;

extern "C" void fn_02092340() {
    sentinel_record::initialize<&data_1049cb94, &data_1049cb98, &data_1049cb9c, &data_1049cba0,
                                &data_100121e8, &data_100121ec>();
}
