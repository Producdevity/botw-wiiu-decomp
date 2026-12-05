#include "botw/sentinel_record.h"

extern "C" unsigned data_1049fb10;

extern "C" float data_1049fb14;

extern "C" float data_1049fb18;

extern "C" unsigned data_1049fb1c;

extern "C" const float data_10025980;

extern "C" const float data_10025984;

extern "C" void fn_021173f8() {
    sentinel_record::initialize<&data_1049fb10, &data_1049fb14, &data_1049fb18, &data_1049fb1c,
                                &data_10025980, &data_10025984>();
}
