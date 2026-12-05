#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d890, data_1048d894, data_1014e4c0,
                            Pointer, data_104892c8, data_1048b1fc, data_1014e458,
                            Pointer, data_10485ed8, data_10486e88, data_1014e448,
                            Pointer, data_10485ed0, data_10486d38, data_1014e438);

extern "C" bool fn_0288c58c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
