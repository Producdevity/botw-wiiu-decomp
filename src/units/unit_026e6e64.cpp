#include "botw/sentinel_record.h"

extern "C" unsigned data_104df134;

extern "C" float data_104df138;

extern "C" float data_104df13c;

extern "C" unsigned data_104df140;

extern "C" const float data_10117548;

extern "C" const float data_1011754c;

extern "C" void fn_026e6e64() {
    sentinel_record::initialize<&data_104df134, &data_104df138, &data_104df13c, &data_104df140,
                                &data_10117548, &data_1011754c>();
}
