#include "botw/sentinel_record.h"

extern "C" unsigned data_104f2dcc;

extern "C" float data_104f2dd0;

extern "C" float data_104f2dd4;

extern "C" unsigned data_104f2dd8;

extern "C" const float data_1016ca90;

extern "C" const float data_1016ca94;

extern "C" void fn_02946568() {
    sentinel_record::initialize<&data_104f2dcc, &data_104f2dd0, &data_104f2dd4, &data_104f2dd8,
                                &data_1016ca90, &data_1016ca94>();
}
