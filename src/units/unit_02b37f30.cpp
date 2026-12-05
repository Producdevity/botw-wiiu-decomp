#include "botw/sentinel_record.h"

extern "C" unsigned data_1050afe8;

extern "C" float data_1050afec;

extern "C" float data_1050aff0;

extern "C" unsigned data_1050aff4;

extern "C" const float data_101ad788;

extern "C" const float data_101ad78c;

extern "C" void fn_02b37f30() {
    sentinel_record::initialize<&data_1050afe8, &data_1050afec, &data_1050aff0, &data_1050aff4,
                                &data_101ad788, &data_101ad78c>();
}
