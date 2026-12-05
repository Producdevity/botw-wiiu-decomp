#include "botw/sentinel_record.h"

extern "C" unsigned data_104adc84;

extern "C" float data_104adc88;

extern "C" float data_104adc8c;

extern "C" unsigned data_104adc90;

extern "C" const float data_1005a4cc;

extern "C" const float data_1005a4d0;

extern "C" void fn_02223d9c() {
    sentinel_record::initialize<&data_104adc84, &data_104adc88, &data_104adc8c, &data_104adc90,
                                &data_1005a4cc, &data_1005a4d0>();
}
