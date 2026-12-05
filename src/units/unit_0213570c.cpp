#include "botw/sentinel_record.h"

extern "C" unsigned data_104a114c;

extern "C" float data_104a1150;

extern "C" float data_104a1154;

extern "C" unsigned data_104a1158;

extern "C" const float data_10029a98;

extern "C" const float data_10029a9c;

extern "C" void fn_0213570c() {
    sentinel_record::initialize<&data_104a114c, &data_104a1150, &data_104a1154, &data_104a1158,
                                &data_10029a98, &data_10029a9c>();
}
