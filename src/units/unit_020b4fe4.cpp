#include "botw/sentinel_record.h"

extern "C" unsigned data_1049d15c;

extern "C" float data_1049d160;

extern "C" float data_1049d164;

extern "C" unsigned data_1049d168;

extern "C" const float data_100153d8;

extern "C" const float data_100153dc;

extern "C" void fn_020b4fe4() {
    sentinel_record::initialize<&data_1049d15c, &data_1049d160, &data_1049d164, &data_1049d168,
                                &data_100153d8, &data_100153dc>();
}
