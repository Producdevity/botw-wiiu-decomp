#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488ba0, data_10488ba4, data_10054a5c,
                            Pointer, data_10488b98, data_10488b9c, data_10054a4c,
                            Pointer, data_10485ed4, data_10486d3c, data_10054a3c,
                            Pointer, data_10485ed0, data_10486d38, data_10054a2c);

extern "C" bool fn_0220e6ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
