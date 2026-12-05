#include "botw/sentinel_record.h"

extern "C" unsigned data_1054b2cc;

extern "C" float data_1054b2d0;

extern "C" float data_1054b2d4;

extern "C" unsigned data_1054b2d8;

extern "C" const float data_1028417c;

extern "C" const float data_10284180;

extern "C" void fn_031275f0() {
    sentinel_record::initialize<&data_1054b2cc, &data_1054b2d0, &data_1054b2d4, &data_1054b2d8,
                                &data_1028417c, &data_10284180>();
}
