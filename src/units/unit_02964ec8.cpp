#include "botw/sentinel_record.h"

extern "C" unsigned data_104f33cc;

extern "C" float data_104f33d0;

extern "C" float data_104f33d4;

extern "C" unsigned data_104f33d8;

extern "C" const float data_1016f130;

extern "C" const float data_1016f134;

extern "C" void fn_02964ec8() {
    sentinel_record::initialize<&data_104f33cc, &data_104f33d0, &data_104f33d4, &data_104f33d8,
                                &data_1016f130, &data_1016f134>();
}
