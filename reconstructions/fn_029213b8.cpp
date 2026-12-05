#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b4e8, data_1048b4ec, data_1016606c,
                            Pointer, data_1048b4e0, data_1048b4e4, data_1016605c,
                            Pointer, data_10485ed8, data_10486e88, data_1016604c,
                            Pointer, data_10485ed0, data_10486d38, data_1016603c);

extern "C" bool fn_029213b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
