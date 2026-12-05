#include "botw/sentinel_record.h"

extern "C" unsigned data_104f36c8;

extern "C" float data_104f36cc;

extern "C" float data_104f36d0;

extern "C" unsigned data_104f36d4;

extern "C" const float data_1016fb44;

extern "C" const float data_1016fb48;

extern "C" void fn_02968fb4() {
    sentinel_record::initialize<&data_104f36c8, &data_104f36cc, &data_104f36d0, &data_104f36d4,
                                &data_1016fb44, &data_1016fb48>();
}
