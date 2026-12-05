#include "botw/sentinel_record.h"

extern "C" unsigned data_104ac360;

extern "C" float data_104ac364;

extern "C" float data_104ac368;

extern "C" unsigned data_104ac36c;

extern "C" const float data_10051f44;

extern "C" const float data_10051f48;

extern "C" void fn_02202a04() {
    sentinel_record::initialize<&data_104ac360, &data_104ac364, &data_104ac368, &data_104ac36c,
                                &data_10051f44, &data_10051f48>();
}
