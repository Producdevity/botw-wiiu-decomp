#include "botw/sentinel_record.h"

extern "C" unsigned data_104b3f68;

extern "C" float data_104b3f6c;

extern "C" float data_104b3f70;

extern "C" unsigned data_104b3f74;

extern "C" const float data_1007625c;

extern "C" const float data_10076260;

extern "C" void fn_022c9040() {
    sentinel_record::initialize<&data_104b3f68, &data_104b3f6c, &data_104b3f70, &data_104b3f74,
                                &data_1007625c, &data_10076260>();
}
