#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b37c, data_1048b378, data_100cbd08,
                            Pointer, data_1048b36c, data_1048b368, data_100cbcf8,
                            Pointer, data_10485ed8, data_10486e88, data_100cbce8,
                            Pointer, data_10485ed0, data_10486d38, data_100cbcd8);

extern "C" bool fn_024e2994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
