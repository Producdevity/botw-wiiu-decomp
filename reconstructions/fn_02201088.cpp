#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a7c, data_10488a80, data_100518c4,
                            Pointer, data_104888cc, data_104888d0, data_100518b4,
                            Pointer, data_10485ed4, data_10486d3c, data_10051894,
                            Pointer, data_10485ed0, data_10486d38, data_10051884);

extern "C" bool fn_02201088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
