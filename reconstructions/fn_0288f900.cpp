#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d914, data_1048d910, data_1014f254,
                            Pointer, data_1048b1b4, data_1048b1b8, data_1014f244,
                            Pointer, data_10485ed8, data_10486e88, data_1014f234,
                            Pointer, data_10485ed0, data_10486d38, data_1014f224);

extern "C" bool fn_0288f900(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
