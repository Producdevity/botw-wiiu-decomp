#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488118, data_1048811c, data_100373d8,
                            Pointer, data_10488110, data_10488114, data_100373c8,
                            Pointer, data_10485ed4, data_10486d3c, data_100373b8,
                            Pointer, data_10485ed0, data_10486d38, data_100373a8);

extern "C" bool fn_0217d9f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
