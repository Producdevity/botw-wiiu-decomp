#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d4b0, data_1048d4ac, data_10140f44,
                            Pointer, data_1048d0d8, data_1048d0dc, data_10140f34,
                            Pointer, data_10485ed8, data_10486e88, data_10140f24,
                            Pointer, data_10485ed0, data_10486d38, data_10140f14);

extern "C" bool fn_02832ac0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
