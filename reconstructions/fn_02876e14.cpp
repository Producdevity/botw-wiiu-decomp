#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d7ec, data_1048d7e8, data_1014b568,
                            Pointer, data_1048b788, data_1048b78c, data_1014b558,
                            Pointer, data_1048b5e0, data_1048b5e4, data_1014b538,
                            Token, data_10485ed8, data_10486e88, data_1014b528,
                            Token, data_10485ed0, data_10486d38, data_1014b518);

extern "C" bool fn_02876e14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
