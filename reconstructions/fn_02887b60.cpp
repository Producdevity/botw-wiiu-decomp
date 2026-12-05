#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d868, data_1048d86c, data_1014da50,
                            Pointer, data_1048b1d4, data_1048b1d8, data_1014da40,
                            Pointer, data_10485ed8, data_10486e88, data_1014da30,
                            Pointer, data_10485ed0, data_10486d38, data_1014da20);

extern "C" bool fn_02887b60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
