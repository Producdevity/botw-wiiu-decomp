#include "botw/sentinel_record.h"

extern "C" unsigned data_104cc280;

extern "C" float data_104cc284;

extern "C" float data_104cc288;

extern "C" unsigned data_104cc28c;

extern "C" const float data_100cb90c;

extern "C" const float data_100cb910;

extern "C" void fn_024df5ac() {
    sentinel_record::initialize<&data_104cc280, &data_104cc284, &data_104cc288, &data_104cc28c,
                                &data_100cb90c, &data_100cb910>();
}
