#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488744, data_10488748, data_100bb6cc,
                            Pointer, data_104875b8, data_104875bc, data_100bb6bc,
                            Pointer, data_10485ed4, data_10486d3c, data_100bb6ac,
                            Pointer, data_10485ed0, data_10486d38, data_100bb69c);

extern "C" bool fn_0245f294(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
