#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d788, data_1048d78c, data_10149ac8,
                            Pointer, data_1048d718, data_1048d71c, data_10149ab8,
                            Pointer, data_10485ed8, data_10486e88, data_10149aa8,
                            Pointer, data_10485ed0, data_10486d38, data_10149a98);

extern "C" bool fn_0286bbf8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
