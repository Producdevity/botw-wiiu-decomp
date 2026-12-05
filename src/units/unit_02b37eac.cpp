#include "botw/sentinel_record.h"

extern "C" unsigned data_1050afc8;

extern "C" float data_1050afcc;

extern "C" float data_1050afd0;

extern "C" unsigned data_1050afd4;

extern "C" const float data_101ad758;

extern "C" const float data_101ad75c;

extern "C" void fn_02b37eac() {
    sentinel_record::initialize<&data_1050afc8, &data_1050afcc, &data_1050afd0, &data_1050afd4,
                                &data_101ad758, &data_101ad75c>();
}
