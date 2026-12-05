#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10490120, data_104940a4, data_102d38dc,
                            Pointer, data_10486d78, data_10486e2c, data_102d38cc,
                            Pointer, data_10485ed4, data_10486d3c, data_102d38bc,
                            Pointer, data_10485ed0, data_10486d38, data_102d38ac);

extern "C" bool fn_0350d424(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
