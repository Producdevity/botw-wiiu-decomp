#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aba4, data_1048aba8, data_100afe14,
                            Pointer, data_104892e0, data_104892e4, data_100afe04,
                            Pointer, data_10485ed4, data_10486d3c, data_100afdf4,
                            Pointer, data_10485ed0, data_10486d38, data_100afde4);

extern "C" bool fn_0241e3a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
