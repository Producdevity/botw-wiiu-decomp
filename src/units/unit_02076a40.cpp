#include "botw/sentinel_record.h"

extern "C" unsigned data_1049b600;

extern "C" float data_1049b604;

extern "C" float data_1049b608;

extern "C" unsigned data_1049b60c;

extern "C" const float data_1000d058;

extern "C" const float data_1000d05c;

extern "C" void fn_02076a40() {
    sentinel_record::initialize<&data_1049b600, &data_1049b604, &data_1049b608, &data_1049b60c,
                                &data_1000d058, &data_1000d05c>();
}
