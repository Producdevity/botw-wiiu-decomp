#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_104974b4, data_104974b8, data_10350acc,
                                    Pointer, data_10485ef8, data_10491370, data_10350954,
                                    Pointer, data_10485ef4, data_10491324, data_103505d4);

extern "C" bool fn_039c8b54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
