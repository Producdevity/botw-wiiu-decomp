#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad6d8;

extern "C" float data_104ad6dc;

extern "C" float data_104ad6e0;

extern "C" unsigned data_104ad6e4;

extern "C" const float data_10058698;

extern "C" const float data_1005869c;

extern "C" void fn_0221bd0c() {
    sentinel_record::initialize<&data_104ad6d8, &data_104ad6dc, &data_104ad6e0, &data_104ad6e4,
                                &data_10058698, &data_1005869c>();
}
