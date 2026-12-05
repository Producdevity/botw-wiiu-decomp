#include "botw/sentinel_record.h"

extern "C" unsigned data_104ace70;

extern "C" float data_104ace74;

extern "C" float data_104ace78;

extern "C" unsigned data_104ace7c;

extern "C" const float data_10055eac;

extern "C" const float data_10055eb0;

extern "C" void fn_0221327c() {
    sentinel_record::initialize<&data_104ace70, &data_104ace74, &data_104ace78, &data_104ace7c,
                                &data_10055eac, &data_10055eb0>();
}
