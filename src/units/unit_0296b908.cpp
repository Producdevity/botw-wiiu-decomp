#include "botw/sentinel_record.h"

extern "C" unsigned data_104f3af8;

extern "C" float data_104f3afc;

extern "C" float data_104f3b00;

extern "C" unsigned data_104f3b04;

extern "C" const float data_1017035c;

extern "C" const float data_10170360;

extern "C" void fn_0296b908() {
    sentinel_record::initialize<&data_104f3af8, &data_104f3afc, &data_104f3b00, &data_104f3b04,
                                &data_1017035c, &data_10170360>();
}
