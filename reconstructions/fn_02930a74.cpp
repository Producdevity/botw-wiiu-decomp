#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d400, data_1048df8c, data_10169264,
                            Pointer, data_1048cba8, data_1048cbac, data_10169254,
                            Pointer, data_10485ed8, data_10486e88, data_10169244,
                            Pointer, data_10485ed0, data_10486d38, data_10169234);

extern "C" bool fn_02930a74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
