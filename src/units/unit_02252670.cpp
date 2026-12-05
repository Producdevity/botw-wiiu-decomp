#include "botw/sentinel_record.h"

extern "C" unsigned data_104affec;

extern "C" float data_104afff0;

extern "C" float data_104afff4;

extern "C" unsigned data_104afff8;

extern "C" const float data_1006218c;

extern "C" const float data_10062190;

extern "C" void fn_02252670() {
    sentinel_record::initialize<&data_104affec, &data_104afff0, &data_104afff4, &data_104afff8,
                                &data_1006218c, &data_10062190>();
}
