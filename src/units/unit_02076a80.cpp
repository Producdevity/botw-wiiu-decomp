#include "botw/sentinel_record.h"

extern "C" unsigned data_1049b610;

extern "C" float data_1049b614;

extern "C" float data_1049b618;

extern "C" unsigned data_1049b61c;

extern "C" const float data_1000d090;

extern "C" const float data_1000d094;

extern "C" void fn_02076a80() {
    sentinel_record::initialize<&data_1049b610, &data_1049b614, &data_1049b618, &data_1049b61c,
                                &data_1000d090, &data_1000d094>();
}
