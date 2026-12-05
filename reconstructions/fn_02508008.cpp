#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b558, data_1048b55c, data_100d256c,
                            Pointer, data_1048b490, data_1048b494, data_100d255c,
                            Pointer, data_10485ed8, data_10486e88, data_100d254c,
                            Pointer, data_10485ed0, data_10486d38, data_100d253c);

extern "C" bool fn_02508008(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
