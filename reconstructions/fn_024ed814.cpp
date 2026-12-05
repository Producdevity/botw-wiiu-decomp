#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b41c, data_1048b418, data_100cda54,
                            Pointer, data_1048b414, data_1048b410, data_100cda44,
                            Pointer, data_10485ed8, data_10486e88, data_100cda34,
                            Pointer, data_10485ed0, data_10486d38, data_100cda24);

extern "C" bool fn_024ed814(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
