#include "botw/sentinel_record.h"

extern "C" unsigned data_1050aea4;

extern "C" float data_1050aea8;

extern "C" float data_1050aeac;

extern "C" unsigned data_1050aeb0;

extern "C" const float data_101ad448;

extern "C" const float data_101ad44c;

extern "C" void fn_02b36338() {
    sentinel_record::initialize<&data_1050aea4, &data_1050aea8, &data_1050aeac, &data_1050aeb0,
                                &data_101ad448, &data_101ad44c>();
}
