#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10495d50, data_10495d4c, data_103397b0,
                            Pointer, data_10490498, data_10495d48, data_103397a0,
                            Pointer, data_10490494, data_10495d40, data_10339790,
                            Pointer, data_10490490, data_104957dc, data_10339780);

extern "C" bool fn_03927468(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
