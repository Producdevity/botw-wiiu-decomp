#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104964c8, data_104964c4, data_10320aa8,
                            Pointer, data_10485f00, data_10491374, data_103209e8,
                            Pointer, data_10485ef8, data_10491370, data_103209c8,
                            Pointer, data_10485ef4, data_10491324, data_103208b8);

extern "C" bool fn_038022a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
