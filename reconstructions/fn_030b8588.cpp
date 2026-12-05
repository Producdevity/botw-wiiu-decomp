#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_104924b8, data_104924bc, data_1027a74c,
                                    Pointer, data_10485ef8, data_10491370, data_1027a6ec,
                                    Pointer, data_10485ef4, data_10491324, data_1027a674);

extern "C" bool fn_030b8588(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
