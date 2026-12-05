#include "botw/sentinel_record.h"

extern "C" unsigned data_1050adcc;

extern "C" float data_1050add0;

extern "C" float data_1050add4;

extern "C" unsigned data_1050add8;

extern "C" const float data_101ad088;

extern "C" const float data_101ad08c;

extern "C" void fn_02b34970() {
    sentinel_record::initialize<&data_1050adcc, &data_1050add0, &data_1050add4, &data_1050add8,
                                &data_101ad088, &data_101ad08c>();
}
