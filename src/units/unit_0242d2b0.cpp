#include "botw/sentinel_record.h"

extern "C" unsigned data_104c6a00;

extern "C" float data_104c6a04;

extern "C" float data_104c6a08;

extern "C" unsigned data_104c6a0c;

extern "C" const float data_100b3250;

extern "C" const float data_100b3254;

extern "C" void fn_0242d2b0() {
    sentinel_record::initialize<&data_104c6a00, &data_104c6a04, &data_104c6a08, &data_104c6a0c,
                                &data_100b3250, &data_100b3254>();
}
