#include "botw/sentinel_record.h"

extern "C" unsigned data_1050d38c;

extern "C" float data_1050d390;

extern "C" float data_1050d394;

extern "C" unsigned data_1050d398;

extern "C" const float data_101b143c;

extern "C" const float data_101b1440;

extern "C" void fn_02b8a550() {
    sentinel_record::initialize<&data_1050d38c, &data_1050d390, &data_1050d394, &data_1050d398,
                                &data_101b143c, &data_101b1440>();
}
