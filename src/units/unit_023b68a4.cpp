#include "botw/sentinel_record.h"

extern "C" unsigned data_104c0ad4;

extern "C" float data_104c0ad8;

extern "C" float data_104c0adc;

extern "C" unsigned data_104c0ae0;

extern "C" const float data_1009ecf0;

extern "C" const float data_1009ecec;

extern "C" void fn_023b68a4() {
    sentinel_record::initialize<&data_104c0ad4, &data_104c0ad8, &data_104c0adc, &data_104c0ae0,
                                &data_1009ecf0, &data_1009ecec>();
}
