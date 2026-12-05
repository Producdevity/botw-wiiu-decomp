#include "botw/sentinel_record.h"

extern "C" unsigned data_1049ae78;

extern "C" float data_1049ae7c;

extern "C" float data_1049ae80;

extern "C" unsigned data_1049ae84;

extern "C" const float data_1000b648;

extern "C" const float data_1000b64c;

extern "C" void fn_0206d424() {
    sentinel_record::initialize<&data_1049ae78, &data_1049ae7c, &data_1049ae80, &data_1049ae84,
                                &data_1000b648, &data_1000b64c>();
}
