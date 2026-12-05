#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104893c0, data_104893c4, data_1006aad4,
                            Pointer, data_10487b60, data_10487b64, data_1006aac4,
                            Pointer, data_10485ed4, data_10486d3c, data_1006aab4,
                            Pointer, data_10485ed0, data_10486d38, data_1006aaa4);

extern "C" bool fn_0227abac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
