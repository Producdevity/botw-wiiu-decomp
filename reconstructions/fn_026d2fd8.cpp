#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c6d4, data_1048c6d8, data_10113a40,
                            Pointer, data_1048b5d0, data_1048b5d4, data_10113a30,
                            Pointer, data_1048b5c8, data_1048b5cc, data_10113a20,
                            Token, data_10485ed8, data_10486e88, data_10113a10,
                            Token, data_10485ed0, data_10486d38, data_10113a00);

extern "C" bool fn_026d2fd8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
