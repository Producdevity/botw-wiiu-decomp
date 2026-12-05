#include "botw/sentinel_record.h"

extern "C" unsigned data_1049cf68;

extern "C" float data_1049cf6c;

extern "C" float data_1049cf70;

extern "C" unsigned data_1049cf74;

extern "C" const float data_10013f00;

extern "C" const float data_10013f04;

extern "C" void fn_020aef08() {
    sentinel_record::initialize<&data_1049cf68, &data_1049cf6c, &data_1049cf70, &data_1049cf74,
                                &data_10013f00, &data_10013f04>();
}
