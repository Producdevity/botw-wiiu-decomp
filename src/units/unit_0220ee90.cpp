#include "botw/sentinel_record.h"

extern "C" unsigned data_104acc40;

extern "C" float data_104acc44;

extern "C" float data_104acc48;

extern "C" unsigned data_104acc4c;

extern "C" const float data_10054da8;

extern "C" const float data_10054dac;

extern "C" void fn_0220ee90() {
    sentinel_record::initialize<&data_104acc40, &data_104acc44, &data_104acc48, &data_104acc4c,
                                &data_10054da8, &data_10054dac>();
}
