#include "botw/sentinel_record.h"

extern "C" unsigned data_104adc74;

extern "C" float data_104adc78;

extern "C" float data_104adc7c;

extern "C" unsigned data_104adc80;

extern "C" const float data_1005a490;

extern "C" const float data_1005a494;

extern "C" void fn_02223d5c() {
    sentinel_record::initialize<&data_104adc74, &data_104adc78, &data_104adc7c, &data_104adc80,
                                &data_1005a490, &data_1005a494>();
}
