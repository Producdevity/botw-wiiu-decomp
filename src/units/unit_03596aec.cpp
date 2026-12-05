#include "botw/sentinel_record.h"

extern "C" unsigned data_10557e58;

extern "C" float data_10557e5c;

extern "C" float data_10557e60;

extern "C" unsigned data_10557e64;

extern "C" const float data_102e77c0;

extern "C" const float data_102e77c4;

extern "C" void fn_03596aec() {
    sentinel_record::initialize<&data_10557e58, &data_10557e5c, &data_10557e60, &data_10557e64,
                                &data_102e77c0, &data_102e77c4>();
}
