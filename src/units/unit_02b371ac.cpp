#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af38;

extern "C" float data_1050af3c;

extern "C" float data_1050af40;

extern "C" unsigned data_1050af44;

extern "C" const float data_101ad5b0;

extern "C" const float data_101ad5b4;

extern "C" void fn_02b371ac() {
    sentinel_record::initialize<&data_1050af38, &data_1050af3c, &data_1050af40, &data_1050af44,
                                &data_101ad5b0, &data_101ad5b4>();
}
