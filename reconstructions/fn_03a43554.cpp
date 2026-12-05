#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3_NONZERO(Chain,
                                    Pointer, data_104974b4, data_104974b8, data_1035df0c,
                                    Pointer, data_10485ef8, data_10491370, data_1035de7c,
                                    Pointer, data_10485ef4, data_10491324, data_1035ddf4);

extern "C" bool fn_03a43554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
