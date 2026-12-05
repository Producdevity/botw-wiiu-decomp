#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489b38, data_10489b3c, data_1007dfd8,
                            Pointer, data_10487d74, data_10487d70, data_1007dfc8,
                            Pointer, data_10485ed4, data_10486d3c, data_1007dfb8,
                            Pointer, data_10485ed0, data_10486d38, data_1007dfa8);

extern "C" bool fn_023005bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
