#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489b8c, data_10489b88, data_1007ed28,
                            Pointer, data_10489b84, data_10489b80, data_1007ed18,
                            Pointer, data_10485ed4, data_10486d3c, data_1007ed08,
                            Pointer, data_10485ed0, data_10486d38, data_1007ecf8);

extern "C" bool fn_0230463c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
