#include "botw/sentinel_record.h"

extern "C" unsigned data_1049cd14;

extern "C" float data_1049cd18;

extern "C" float data_1049cd1c;

extern "C" unsigned data_1049cd20;

extern "C" const float data_1001263c;

extern "C" const float data_10012640;

extern "C" void fn_02092ff0() {
    sentinel_record::initialize<&data_1049cd14, &data_1049cd18, &data_1049cd1c, &data_1049cd20,
                                &data_1001263c, &data_10012640>();
}
