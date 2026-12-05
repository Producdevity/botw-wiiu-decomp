#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ae60;

extern "C" float data_1050ae64;

extern "C" float data_1050ae68;

extern "C" unsigned data_1050ae6c;

extern "C" const float data_101ad3c8;

extern "C" const float data_101ad3cc;

extern "C" void fn_02b35efc() {
    sentinel_record::initialize<&data_1050ae60, &data_1050ae64, &data_1050ae68, &data_1050ae6c,
                                &data_101ad3c8, &data_101ad3cc>();
}
