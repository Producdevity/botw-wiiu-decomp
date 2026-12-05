#include "botw/sentinel_record.h"

extern "C" unsigned data_1050fd24;

extern "C" float data_1050fd28;

extern "C" float data_1050fd2c;

extern "C" unsigned data_1050fd30;

extern "C" const float data_101bf4d0;

extern "C" const float data_101bf4d4;

extern "C" void fn_02c03484() {
    sentinel_record::initialize<&data_1050fd24, &data_1050fd28, &data_1050fd2c, &data_1050fd30,
                                &data_101bf4d0, &data_101bf4d4>();
}
