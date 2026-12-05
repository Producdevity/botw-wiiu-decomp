#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c69c, data_1048c6a0, data_10112b4c,
                            Pointer, data_1048bcb0, data_1048bcb4, data_10112b3c,
                            Pointer, data_1048b288, data_1048b284, data_10112b1c,
                            Token, data_10485ed8, data_10486e88, data_10112b0c,
                            Token, data_10485ed0, data_10486d38, data_10112afc);

extern "C" bool fn_026cc3c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
