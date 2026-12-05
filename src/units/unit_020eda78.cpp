#include "botw/sentinel_record.h"

extern "C" unsigned data_1049ec4c;

extern "C" float data_1049ec50;

extern "C" float data_1049ec54;

extern "C" unsigned data_1049ec58;

extern "C" const float data_1001dbf0;

extern "C" const float data_1001dbf4;

extern "C" void fn_020eda78() {
    sentinel_record::initialize<&data_1049ec4c, &data_1049ec50, &data_1049ec54, &data_1049ec58,
                                &data_1001dbf0, &data_1001dbf4>();
}
