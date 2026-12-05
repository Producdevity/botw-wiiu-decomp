#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cad0, data_1048cacc, data_10121bb0,
                            Pointer, data_1048b288, data_1048b284, data_10121ba0,
                            Pointer, data_10485ed8, data_10486e88, data_10121b90,
                            Pointer, data_10485ed0, data_10486d38, data_10121b80);

extern "C" bool fn_02740e80(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
