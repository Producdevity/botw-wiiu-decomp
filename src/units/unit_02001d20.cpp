#include "botw/sentinel_record.h"

extern "C" unsigned data_1049909c;

extern "C" float data_104990a0;

extern "C" float data_104990a4;

extern "C" unsigned data_104990a8;

extern "C" const float data_10000ba4;

extern "C" const float data_10000ba8;

extern "C" void fn_02001d20() {
    sentinel_record::initialize<&data_1049909c, &data_104990a0, &data_104990a4, &data_104990a8,
                                &data_10000ba4, &data_10000ba8>();
}
