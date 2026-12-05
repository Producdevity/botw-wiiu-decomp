#include "botw/sentinel_record.h"

extern "C" unsigned data_1050aef8;

extern "C" float data_1050aefc;

extern "C" float data_1050af00;

extern "C" unsigned data_1050af04;

extern "C" const float data_101ad510;

extern "C" const float data_101ad514;

extern "C" void fn_02b36b14() {
    sentinel_record::initialize<&data_1050aef8, &data_1050aefc, &data_1050af00, &data_1050af04,
                                &data_101ad510, &data_101ad514>();
}
