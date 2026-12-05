#include "botw/sentinel_record.h"

extern "C" unsigned data_1049f64c;

extern "C" float data_1049f650;

extern "C" float data_1049f654;

extern "C" unsigned data_1049f658;

extern "C" const float data_10021908;

extern "C" const float data_1002190c;

extern "C" void fn_02104c6c() {
    sentinel_record::initialize<&data_1049f64c, &data_1049f650, &data_1049f654, &data_1049f658,
                                &data_10021908, &data_1002190c>();
}
