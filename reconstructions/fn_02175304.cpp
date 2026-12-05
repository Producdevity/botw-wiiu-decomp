#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488080, data_10488084, data_10035e50,
                            Pointer, data_10487eb8, data_10487ebc, data_10035e40,
                            Pointer, data_10485ed4, data_10486d3c, data_10035e30,
                            Pointer, data_10485ed0, data_10486d38, data_10035e20);

extern "C" bool fn_02175304(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
