#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d5c0, data_1048d5c4, data_101436ec,
                            Pointer, data_1048d0d8, data_1048d0dc, data_101436dc,
                            Pointer, data_10485ed8, data_10486e88, data_101436cc,
                            Pointer, data_10485ed0, data_10486d38, data_101436bc);

extern "C" bool fn_02841a4c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
