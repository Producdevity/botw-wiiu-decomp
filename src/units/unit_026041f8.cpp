#include "botw/sentinel_record.h"

extern "C" unsigned data_104d60c4;

extern "C" float data_104d60c8;

extern "C" float data_104d60cc;

extern "C" unsigned data_104d60d0;

extern "C" const float data_100f4b7c;

extern "C" const float data_100f4b80;

extern "C" void fn_026041f8() {
    sentinel_record::initialize<&data_104d60c4, &data_104d60c8, &data_104d60cc, &data_104d60d0,
                                &data_100f4b7c, &data_100f4b80>();
}
