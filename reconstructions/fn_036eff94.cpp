#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10495d60, data_10495d5c, data_10306be0,
                            Pointer, data_10490498, data_10495d48, data_10306bd0,
                            Pointer, data_10490494, data_10495d40, data_10306bc0,
                            Pointer, data_10490490, data_104957dc, data_10306b70);

extern "C" bool fn_036eff94(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
