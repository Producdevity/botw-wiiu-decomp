#include "botw/teardown.h"

extern "C" void fn_03180688(void* object, unsigned flags);

extern "C" void fn_02b8c374(void* object, unsigned flags) {
    teardown::destroy<fn_03180688, 0, 0>(object, flags);
}

extern "C" unsigned data_1050d75c;

extern "C" float data_1050d760;

extern "C" float data_1050d764;

extern "C" unsigned data_1050d768;

extern "C" const float data_101b193c;

extern "C" const float data_101b1940;

extern "C" void fn_02b8c57c() {
    data_1050d75c = 0;
    data_1050d760 = data_101b193c;
    data_1050d764 = data_101b1940;
    data_1050d768 = 0x8004efu;
}
