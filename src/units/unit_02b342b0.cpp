#include "botw/sentinel_record.h"

extern "C" unsigned data_1050ad88;

extern "C" float data_1050ad8c;

extern "C" float data_1050ad90;

extern "C" unsigned data_1050ad94;

extern "C" const float data_101acfc8;

extern "C" const float data_101acfcc;

extern "C" void fn_02b342b0() {
    sentinel_record::initialize<&data_1050ad88, &data_1050ad8c, &data_1050ad90, &data_1050ad94,
                                &data_101acfc8, &data_101acfcc>();
}
