#include "botw/sentinel_record.h"

extern "C" unsigned data_1050afd8;

extern "C" float data_1050afdc;

extern "C" float data_1050afe0;

extern "C" unsigned data_1050afe4;

extern "C" const float data_101ad780;

extern "C" const float data_101ad784;

extern "C" void fn_02b37ef0() {
    sentinel_record::initialize<&data_1050afd8, &data_1050afdc, &data_1050afe0, &data_1050afe4,
                                &data_101ad780, &data_101ad784>();
}
