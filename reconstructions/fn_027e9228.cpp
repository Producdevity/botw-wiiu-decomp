#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b268, data_1048b264, data_10136f48,
                            Pointer, data_1048b260, data_1048b25c, data_10136f38,
                            Pointer, data_10485ed8, data_10486e88, data_10136f28,
                            Pointer, data_10485ed0, data_10486d38, data_10136f18);

extern "C" bool fn_027e9228(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
