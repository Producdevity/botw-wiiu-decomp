#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a3e8, data_1048a3e4, data_100af484,
                            Pointer, data_10489c30, data_10489c34, data_100af44c,
                            Pointer, data_10485ed4, data_10486d3c, data_100af43c,
                            Pointer, data_10485ed0, data_10486d38, data_100af42c);

extern "C" bool fn_0241bb0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
