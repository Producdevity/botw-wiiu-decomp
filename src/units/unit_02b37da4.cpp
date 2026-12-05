#include "botw/sentinel_record.h"

extern "C" unsigned data_1050afb8;

extern "C" float data_1050afbc;

extern "C" float data_1050afc0;

extern "C" unsigned data_1050afc4;

extern "C" const float data_101ad730;

extern "C" const float data_101ad734;

extern "C" void fn_02b37da4() {
    sentinel_record::initialize<&data_1050afb8, &data_1050afbc, &data_1050afc0, &data_1050afc4,
                                &data_101ad730, &data_101ad734>();
}
