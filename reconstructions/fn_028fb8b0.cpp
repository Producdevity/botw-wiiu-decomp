#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dc70, data_1048dc6c, data_1015e668,
                            Pointer, data_1048ca3c, data_1048ca38, data_1015e658,
                            Pointer, data_10485ed8, data_10486e88, data_1015e648,
                            Pointer, data_10485ed0, data_10486d38, data_1015e638);

extern "C" bool fn_028fb8b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
