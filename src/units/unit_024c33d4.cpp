#include "botw/sentinel_record.h"

extern "C" unsigned data_104cb7fc;

extern "C" float data_104cb800;

extern "C" float data_104cb804;

extern "C" unsigned data_104cb808;

extern "C" const float data_100c7c40;

extern "C" const float data_100c7c44;

extern "C" void fn_024c33d4() {
    sentinel_record::initialize<&data_104cb7fc, &data_104cb800, &data_104cb804, &data_104cb808,
                                &data_100c7c40, &data_100c7c44>();
}
