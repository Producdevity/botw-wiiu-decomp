#include "botw/sentinel_record.h"

extern "C" unsigned data_104eca9c;

extern "C" float data_104ecaa0;

extern "C" float data_104ecaa4;

extern "C" unsigned data_104ecaa8;

extern "C" const float data_10154108;

extern "C" const float data_10154104;

extern "C" void fn_028a67a0() {
    sentinel_record::initialize<&data_104eca9c, &data_104ecaa0, &data_104ecaa4, &data_104ecaa8,
                                &data_10154108, &data_10154104>();
}
