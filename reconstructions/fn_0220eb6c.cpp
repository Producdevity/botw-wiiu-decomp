#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488bb0, data_10488bb4, data_10054c0c,
                            Pointer, data_10487c80, data_10487c84, data_10054bfc,
                            Pointer, data_10485ed4, data_10486d3c, data_10054bec,
                            Pointer, data_10485ed0, data_10486d38, data_10054bdc);

extern "C" bool fn_0220eb6c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
