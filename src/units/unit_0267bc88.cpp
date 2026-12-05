#include "botw/sentinel_record.h"

extern "C" unsigned data_104dbea4;

extern "C" float data_104dbea8;

extern "C" float data_104dbeac;

extern "C" unsigned data_104dbeb0;

extern "C" const float data_101077ec;

extern "C" const float data_101077f0;

extern "C" void fn_0267bc88() {
    sentinel_record::initialize<&data_104dbea4, &data_104dbea8, &data_104dbeac, &data_104dbeb0,
                                &data_101077ec, &data_101077f0>();
}
