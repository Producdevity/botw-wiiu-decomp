#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ccdc, data_1048cce0, data_10129a80,
                            Pointer, data_1048c5ec, data_1048c5f0, data_10129a70,
                            Pointer, data_10485ed8, data_10486e88, data_10129a60,
                            Pointer, data_10485ed0, data_10486d38, data_10129a50);

extern "C" bool fn_02772bb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
