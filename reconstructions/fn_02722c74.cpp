#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c8ec, data_1048c8f0, data_1011da70,
                            Pointer, data_1048c0d0, data_1048c0cc, data_1011da50,
                            Pointer, data_10485ed8, data_10486e88, data_1011d9d8,
                            Pointer, data_10485ed0, data_10486d38, data_1011d9c8);

extern "C" bool fn_02722c74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
