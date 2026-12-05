#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0a84;

extern "C" float data_104d0a88;

extern "C" float data_104d0a8c;

extern "C" unsigned data_104d0a90;

extern "C" const float data_100df03c;

extern "C" const float data_100df040;

extern "C" void fn_0255cdd0() {
    sentinel_record::initialize<&data_104d0a84, &data_104d0a88, &data_104d0a8c, &data_104d0a90,
                                &data_100df03c, &data_100df040>();
}
