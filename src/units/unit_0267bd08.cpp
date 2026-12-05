#include "botw/sentinel_record.h"

extern "C" unsigned data_104dbec4;

extern "C" float data_104dbec8;

extern "C" float data_104dbecc;

extern "C" unsigned data_104dbed0;

extern "C" const float data_10107864;

extern "C" const float data_10107868;

extern "C" void fn_0267bd08() {
    sentinel_record::initialize<&data_104dbec4, &data_104dbec8, &data_104dbecc, &data_104dbed0,
                                &data_10107864, &data_10107868>();
}
