#include "botw/sentinel_record.h"

extern "C" unsigned data_1049e58c;

extern "C" float data_1049e590;

extern "C" float data_1049e594;

extern "C" unsigned data_1049e598;

extern "C" const float data_1001be48;

extern "C" const float data_1001be4c;

extern "C" void fn_020dde70() {
    sentinel_record::initialize<&data_1049e58c, &data_1049e590, &data_1049e594, &data_1049e598,
                                &data_1001be48, &data_1001be4c>();
}
