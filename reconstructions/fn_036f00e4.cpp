#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10495d68, data_10495d64, data_10306d68,
                            Pointer, data_10495d50, data_10495d4c, data_10306be0,
                            Pointer, data_10490498, data_10495d48, data_10306bd0,
                            Token, data_10490494, data_10495d40, data_10306bc0,
                            Token, data_10490490, data_104957dc, data_10306b70);

extern "C" bool fn_036f00e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
