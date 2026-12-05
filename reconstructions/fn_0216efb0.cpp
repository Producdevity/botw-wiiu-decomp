#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487fd4, data_10487fd8, data_10034880,
                            Pointer, data_10487fcc, data_10487fd0, data_10034870,
                            Pointer, data_10485ed4, data_10486d3c, data_10034860,
                            Pointer, data_10485ed0, data_10486d38, data_10034850);

extern "C" bool fn_0216efb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
