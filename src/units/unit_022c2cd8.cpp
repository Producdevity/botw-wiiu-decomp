#include "botw/sentinel_record.h"

extern "C" unsigned data_104b3bec;

extern "C" float data_104b3bf0;

extern "C" float data_104b3bf4;

extern "C" unsigned data_104b3bf8;

extern "C" const float data_10074d80;

extern "C" const float data_10074d84;

extern "C" void fn_022c2cd8() {
    sentinel_record::initialize<&data_104b3bec, &data_104b3bf0, &data_104b3bf4, &data_104b3bf8,
                                &data_10074d80, &data_10074d84>();
}
