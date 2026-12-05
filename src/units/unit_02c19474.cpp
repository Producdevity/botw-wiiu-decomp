#include "botw/sentinel_record.h"

extern "C" unsigned data_10510860;

extern "C" float data_10510864;

extern "C" float data_10510868;

extern "C" unsigned data_1051086c;

extern "C" const float data_101c0714;

extern "C" const float data_101c0718;

extern "C" void fn_02c19474() {
    sentinel_record::initialize<&data_10510860, &data_10510864, &data_10510868, &data_1051086c,
                                &data_101c0714, &data_101c0718>();
}
