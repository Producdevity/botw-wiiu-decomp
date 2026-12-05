#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b468, data_1048b46c, data_100cf550,
                            Pointer, data_1048b460, data_1048b464, data_100cf540,
                            Pointer, data_10485ed8, data_10486e88, data_100cf530,
                            Pointer, data_10485ed0, data_10486d38, data_100cf520);

extern "C" bool fn_024f89b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
