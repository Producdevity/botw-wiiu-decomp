#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de78, data_1048de74, data_10165758,
                            Pointer, data_1048de70, data_1048de6c, data_10165748,
                            Pointer, data_10485ed8, data_10486e88, data_10165738,
                            Pointer, data_10485ed0, data_10486d38, data_10165728);

extern "C" bool fn_0291e9e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
