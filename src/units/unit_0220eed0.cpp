#include "botw/sentinel_record.h"

extern "C" unsigned data_104acc50;

extern "C" float data_104acc54;

extern "C" float data_104acc58;

extern "C" unsigned data_104acc5c;

extern "C" const float data_10054de0;

extern "C" const float data_10054de4;

extern "C" void fn_0220eed0() {
    sentinel_record::initialize<&data_104acc50, &data_104acc54, &data_104acc58, &data_104acc5c,
                                &data_10054de0, &data_10054de4>();
}
