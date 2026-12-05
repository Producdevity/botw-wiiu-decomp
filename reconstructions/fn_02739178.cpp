#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ca9c, data_1048caa0, data_10120b68,
                            Pointer, data_1048ca94, data_1048ca98, data_10120b58,
                            Pointer, data_10485ed8, data_10486e88, data_10120b48,
                            Pointer, data_10485ed0, data_10486d38, data_10120b38);

extern "C" bool fn_02739178(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
