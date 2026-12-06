#include "botw/zeroed_pair.h"

extern "C" void* fn_02115f40(void* storage) { return zeroed_pair::construct(storage); }

extern "C" unsigned data_1049fac8;

extern "C" float data_1049facc;

extern "C" float data_1049fad0;

extern "C" unsigned data_1049fad4;

extern "C" const float data_10025570;

extern "C" const float data_10025574;

extern "C" void fn_02115f80() {
    data_1049fac8 = 0;
    data_1049facc = data_10025570;
    data_1049fad0 = data_10025574;
    data_1049fad4 = 0x8004efu;
}
