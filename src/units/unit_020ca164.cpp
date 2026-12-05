#include "botw/sentinel_record.h"

extern "C" unsigned data_1049da60;

extern "C" float data_1049da64;

extern "C" float data_1049da68;

extern "C" unsigned data_1049da6c;

extern "C" const float data_1001877c;

extern "C" const float data_10018780;

extern "C" void fn_020ca164() {
    sentinel_record::initialize<&data_1049da60, &data_1049da64, &data_1049da68, &data_1049da6c,
                                &data_1001877c, &data_10018780>();
}
