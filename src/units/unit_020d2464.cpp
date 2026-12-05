#include "botw/sentinel_record.h"

extern "C" unsigned data_1049db7c;

extern "C" float data_1049db80;

extern "C" float data_1049db84;

extern "C" unsigned data_1049db88;

extern "C" const float data_10019bc8;

extern "C" const float data_10019bcc;

extern "C" void fn_020d2464() {
    sentinel_record::initialize<&data_1049db7c, &data_1049db80, &data_1049db84, &data_1049db88,
                                &data_10019bc8, &data_10019bcc>();
}
