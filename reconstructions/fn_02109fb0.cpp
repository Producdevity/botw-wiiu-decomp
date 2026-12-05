#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104878dc, data_104878e0, data_10022d18,
                            Pointer, data_104878d4, data_104878d8, data_10022d08,
                            Pointer, data_10485ed4, data_10486d3c, data_10022cf8,
                            Pointer, data_10485ed0, data_10486d38, data_10022ce8);

extern "C" bool fn_02109fb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
