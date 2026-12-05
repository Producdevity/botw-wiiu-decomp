#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af78;

extern "C" float data_1050af7c;

extern "C" float data_1050af80;

extern "C" unsigned data_1050af84;

extern "C" const float data_101ad6b0;

extern "C" const float data_101ad6b4;

extern "C" void fn_02b37950() {
    sentinel_record::initialize<&data_1050af78, &data_1050af7c, &data_1050af80, &data_1050af84,
                                &data_101ad6b0, &data_101ad6b4>();
}
