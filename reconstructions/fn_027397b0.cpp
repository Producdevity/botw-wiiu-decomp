#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048caa4, data_1048caa8, data_10120e48,
                            Pointer, data_1048ca94, data_1048ca98, data_10120e38,
                            Pointer, data_10485ed8, data_10486e88, data_10120e28,
                            Pointer, data_10485ed0, data_10486d38, data_10120e18);

extern "C" bool fn_027397b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
