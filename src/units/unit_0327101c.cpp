#include "botw/sentinel_record.h"

extern "C" unsigned data_1054ca00;

extern "C" float data_1054ca04;

extern "C" float data_1054ca08;

extern "C" unsigned data_1054ca0c;

extern "C" const float data_1029c1b0;

extern "C" const float data_1029c1b4;

extern "C" void fn_0327101c() {
    sentinel_record::initialize<&data_1054ca00, &data_1054ca04, &data_1054ca08, &data_1054ca0c,
                                &data_1029c1b0, &data_1029c1b4>();
}
