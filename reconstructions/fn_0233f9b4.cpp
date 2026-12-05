#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489f0c, data_10489f10, data_10089178,
                            Pointer, data_104880c0, data_104880c4, data_10089168,
                            Pointer, data_10485ed4, data_10486d3c, data_10089158,
                            Pointer, data_10485ed0, data_10486d38, data_10089148);

extern "C" bool fn_0233f9b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
