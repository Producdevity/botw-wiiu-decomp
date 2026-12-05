#include "botw/sentinel_record.h"

extern "C" unsigned data_104d08e0;

extern "C" float data_104d08e4;

extern "C" float data_104d08e8;

extern "C" unsigned data_104d08ec;

extern "C" const float data_100de954;

extern "C" const float data_100de958;

extern "C" void fn_0255a958() {
    sentinel_record::initialize<&data_104d08e0, &data_104d08e4, &data_104d08e8, &data_104d08ec,
                                &data_100de954, &data_100de958>();
}
