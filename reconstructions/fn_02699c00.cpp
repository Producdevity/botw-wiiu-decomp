#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c4e4, data_1048c4e0, data_1010b418,
                            Pointer, data_1048b3d8, data_1048b3dc, data_1010b318,
                            Pointer, data_10485ed8, data_10486e88, data_1010b308,
                            Pointer, data_10485ed0, data_10486d38, data_1010b2f8);

extern "C" bool fn_02699c00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
