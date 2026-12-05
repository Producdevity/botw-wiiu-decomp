#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048acc4, data_1048acc8, data_100b2e54,
                            Pointer, data_10487bbc, data_10487bc0, data_100b2e44,
                            Pointer, data_10485ed4, data_10486d3c, data_100b2e34,
                            Pointer, data_10485ed0, data_10486d38, data_100b2e24);

extern "C" bool fn_0242d160(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
