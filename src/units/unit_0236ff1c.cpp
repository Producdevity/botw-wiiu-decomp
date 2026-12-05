#include "botw/sentinel_record.h"

extern "C" unsigned data_104bc8b0;

extern "C" float data_104bc8b4;

extern "C" float data_104bc8b8;

extern "C" unsigned data_104bc8bc;

extern "C" const float data_10091cd0;

extern "C" const float data_10091cd4;

extern "C" void fn_0236ff1c() {
    sentinel_record::initialize<&data_104bc8b0, &data_104bc8b4, &data_104bc8b8, &data_104bc8bc,
                                &data_10091cd0, &data_10091cd4>();
}
