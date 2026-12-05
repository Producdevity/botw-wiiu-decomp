#include "botw/sentinel_record.h"

extern "C" unsigned data_1050af88;

extern "C" float data_1050af8c;

extern "C" float data_1050af90;

extern "C" unsigned data_1050af94;

extern "C" const float data_101ad6d8;

extern "C" const float data_101ad6dc;

extern "C" void fn_02b37ae4() {
    sentinel_record::initialize<&data_1050af88, &data_1050af8c, &data_1050af90, &data_1050af94,
                                &data_101ad6d8, &data_101ad6dc>();
}
