#include "botw/sentinel_record.h"

extern "C" unsigned data_1050aff8;

extern "C" float data_1050affc;

extern "C" float data_1050b000;

extern "C" unsigned data_1050b004;

extern "C" const float data_101ad790;

extern "C" const float data_101ad794;

extern "C" void fn_02b38058() {
    sentinel_record::initialize<&data_1050aff8, &data_1050affc, &data_1050b000, &data_1050b004,
                                &data_101ad790, &data_101ad794>();
}
