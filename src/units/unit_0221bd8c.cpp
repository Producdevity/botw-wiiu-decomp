#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad6f8;

extern "C" float data_104ad6fc;

extern "C" float data_104ad700;

extern "C" unsigned data_104ad704;

extern "C" const float data_10058730;

extern "C" const float data_10058734;

extern "C" void fn_0221bd8c() {
    sentinel_record::initialize<&data_104ad6f8, &data_104ad6fc, &data_104ad700, &data_104ad704,
                                &data_10058730, &data_10058734>();
}
