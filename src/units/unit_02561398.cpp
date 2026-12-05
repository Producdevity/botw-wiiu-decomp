#include "botw/sentinel_record.h"

extern "C" unsigned data_104d0cfc;

extern "C" float data_104d0d00;

extern "C" float data_104d0d04;

extern "C" unsigned data_104d0d08;

extern "C" const float data_100dffd0;

extern "C" const float data_100dffd4;

extern "C" void fn_02561398() {
    sentinel_record::initialize<&data_104d0cfc, &data_104d0d00, &data_104d0d04, &data_104d0d08,
                                &data_100dffd0, &data_100dffd4>();
}
