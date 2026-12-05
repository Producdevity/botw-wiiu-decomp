#include "botw/sentinel_record.h"

extern "C" unsigned data_104b5e94;

extern "C" float data_104b5e98;

extern "C" float data_104b5e9c;

extern "C" unsigned data_104b5ea0;

extern "C" const float data_1007c340;

extern "C" const float data_1007c344;

extern "C" void fn_022f6008() {
    sentinel_record::initialize<&data_104b5e94, &data_104b5e98, &data_104b5e9c, &data_104b5ea0,
                                &data_1007c340, &data_1007c344>();
}
