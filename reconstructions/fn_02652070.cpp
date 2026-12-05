#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c1e8, data_1048c1ec, data_10100698,
                            Pointer, data_1048b7a8, data_1048b7ac, data_10100630,
                            Pointer, data_10485ed8, data_10486e88, data_10100620,
                            Pointer, data_10485ed0, data_10486d38, data_10100610);

extern "C" bool fn_02652070(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
