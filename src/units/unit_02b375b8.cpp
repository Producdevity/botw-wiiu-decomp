#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af58;

extern "C" float data_1050af5c;

extern "C" float data_1050af60;

extern "C" unsigned data_1050af64;

extern "C" const float data_101ad640;

extern "C" const float data_101ad644;

extern "C" void fn_02b375b8() {
    sentinel_record::initialize<&data_1050af58, &data_1050af5c, &data_1050af60, &data_1050af64,
                                &data_101ad640, &data_101ad644>();
}
