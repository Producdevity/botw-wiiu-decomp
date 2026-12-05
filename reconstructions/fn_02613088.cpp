#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bf80, data_1048bf7c, data_100f67c0,
                            Pointer, data_1048b5c8, data_1048b5cc, data_100f67a0,
                            Pointer, data_10485ed8, data_10486e88, data_100f6728,
                            Pointer, data_10485ed0, data_10486d38, data_100f6718);

extern "C" bool fn_02613088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
