#include "botw/zeroed_pair.h"

extern "C" void* fn_02dcaf68(void* storage) { return zeroed_pair::construct(storage); }

extern "C" int fn_0339a0d0(void*);

extern "C" int fn_02dcb694(void* object) {
    if (object != 0 && fn_0339a0d0(object) != 0) {
        return 1;
    }
    return 0;
}
