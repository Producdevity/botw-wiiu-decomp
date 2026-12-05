#include "botw/sentinel_record.h"

extern "C" unsigned data_1049fb40;

extern "C" float data_1049fb44;

extern "C" float data_1049fb48;

extern "C" unsigned data_1049fb4c;

extern "C" const float data_10025cd8;

extern "C" const float data_10025cdc;

extern "C" void fn_0211850c() {
    sentinel_record::initialize<&data_1049fb40, &data_1049fb44, &data_1049fb48, &data_1049fb4c,
                                &data_10025cd8, &data_10025cdc>();
}
