#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af98;

extern "C" float data_1050af9c;

extern "C" float data_1050afa0;

extern "C" unsigned data_1050afa4;

extern "C" const float data_101ad700;

extern "C" const float data_101ad704;

extern "C" void fn_02b37b28() {
    sentinel_record::initialize<&data_1050af98, &data_1050af9c, &data_1050afa0, &data_1050afa4,
                                &data_101ad700, &data_101ad704>();
}
