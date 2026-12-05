#include "botw/sentinel_record.h"

extern "C" unsigned data_104de550;

extern "C" float data_104de554;

extern "C" float data_104de558;

extern "C" unsigned data_104de55c;

extern "C" const float data_1011267c;

extern "C" const float data_10112680;

extern "C" void fn_026c9d78() {
    sentinel_record::initialize<&data_104de550, &data_104de554, &data_104de558, &data_104de55c,
                                &data_1011267c, &data_10112680>();
}
