#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487e60, data_10487e64, data_1003094c,
                            Pointer, data_10487e58, data_10487e5c, data_1003093c,
                            Pointer, data_10485ed4, data_10486d3c, data_1003092c,
                            Pointer, data_10485ed0, data_10486d38, data_1003091c);

extern "C" bool fn_0215a0dc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
