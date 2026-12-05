#include "botw/sentinel_record.h"

extern "C" unsigned data_104de78c;

extern "C" float data_104de790;

extern "C" float data_104de794;

extern "C" unsigned data_104de798;

extern "C" const float data_10113e48;

extern "C" const float data_10113e4c;

extern "C" void fn_026d42ac() {
    sentinel_record::initialize<&data_104de78c, &data_104de790, &data_104de794, &data_104de798,
                                &data_10113e48, &data_10113e4c>();
}
