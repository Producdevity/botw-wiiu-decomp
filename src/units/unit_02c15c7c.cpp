#include "botw/sentinel_record.h"

extern "C" unsigned data_10510450;

extern "C" float data_10510454;

extern "C" float data_10510458;

extern "C" unsigned data_1051045c;

extern "C" const float data_101c04ec;

extern "C" const float data_101c04f0;

extern "C" void fn_02c15c7c() {
    sentinel_record::initialize<&data_10510450, &data_10510454, &data_10510458, &data_1051045c,
                                &data_101c04ec, &data_101c04f0>();
}
