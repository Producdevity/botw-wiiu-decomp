#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cef8, data_1048cefc, data_101330b8,
                            Pointer, data_1048b4f8, data_1048b4fc, data_10133078,
                            Pointer, data_10485ed8, data_10486e88, data_10133068,
                            Pointer, data_10485ed0, data_10486d38, data_10133058);

extern "C" bool fn_027d15a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
