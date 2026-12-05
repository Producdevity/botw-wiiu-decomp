#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d660, data_1048d664, data_10145a88,
                            Pointer, data_1048d658, data_1048d65c, data_10145a78,
                            Pointer, data_10485ed8, data_10486e88, data_10145a68,
                            Pointer, data_10485ed0, data_10486d38, data_10145a58);

extern "C" bool fn_0284ebf4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
