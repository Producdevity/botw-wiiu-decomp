#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c00c, data_1048c010, data_10100bb8,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10100ba8,
                            Pointer, data_10485ed8, data_10486e88, data_10100b98,
                            Pointer, data_10485ed0, data_10486d38, data_10100b88);

extern "C" bool fn_02653358(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
