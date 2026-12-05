#include "botw/sentinel_record.h"

extern "C" unsigned data_104ad548;

extern "C" float data_104ad54c;

extern "C" float data_104ad550;

extern "C" unsigned data_104ad554;

extern "C" const float data_10058188;

extern "C" const float data_1005818c;

extern "C" void fn_0221aa34() {
    sentinel_record::initialize<&data_104ad548, &data_104ad54c, &data_104ad550, &data_104ad554,
                                &data_10058188, &data_1005818c>();
}
