#include "botw/sentinel_record.h"

extern "C" unsigned data_104ec510;

extern "C" float data_104ec514;

extern "C" float data_104ec518;

extern "C" unsigned data_104ec51c;

extern "C" const float data_10151c38;

extern "C" const float data_10151c3c;

extern "C" void fn_02899a44() {
    sentinel_record::initialize<&data_104ec510, &data_104ec514, &data_104ec518, &data_104ec51c,
                                &data_10151c38, &data_10151c3c>();
}
