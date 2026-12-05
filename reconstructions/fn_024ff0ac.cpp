#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b4c0, data_1048b4c4, data_100d08d0,
                            Pointer, data_1048b480, data_1048b484, data_100d08c0,
                            Pointer, data_104892c8, data_1048b1fc, data_100d0880,
                            Token, data_10485ed8, data_10486e88, data_100d0870,
                            Token, data_10485ed0, data_10486d38, data_100d0860);

extern "C" bool fn_024ff0ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
