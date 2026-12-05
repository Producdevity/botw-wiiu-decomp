#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ae94;

extern "C" float data_1050ae98;

extern "C" float data_1050ae9c;

extern "C" unsigned data_1050aea0;

extern "C" const float data_101ad420;

extern "C" const float data_101ad424;

extern "C" void fn_02b36124() {
    sentinel_record::initialize<&data_1050ae94, &data_1050ae98, &data_1050ae9c, &data_1050aea0,
                                &data_101ad420, &data_101ad424>();
}
