#include "botw/ghs_intrinsics.h"

extern "C" void fn_02a3e628(void* context);

extern "C" void fn_02482adc(void* context);

extern "C" void fn_02482b48(void* context) {
    __schedule_barrier();
    fn_02a3e628(context);
    fn_02482adc(context);
}

extern "C" bool fn_02483b20(void* p) { return false; }

extern "C" bool fn_02483b2c(void* p) { return false; }

extern "C" bool fn_02483b34(void* p) { return false; }

extern "C" bool fn_02483b44(void* p) { return false; }

extern "C" const float data_100c1450;

extern "C" float fn_02483c34(void* p) { return data_100c1450; }
