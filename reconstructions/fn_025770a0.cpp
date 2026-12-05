#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048baf0, data_1048baec, data_100e3810,
                            Pointer, data_1048b214, data_1048b218, data_100e3800,
                            Pointer, data_10485ed8, data_10486e88, data_100e37f0,
                            Pointer, data_10485ed0, data_10486d38, data_100e37e0);

extern "C" bool fn_025770a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
