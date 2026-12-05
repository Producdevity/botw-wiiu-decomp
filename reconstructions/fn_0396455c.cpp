#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10496c20, data_10497340, data_10343a38,
                            Pointer, data_10487448, data_10496658, data_10343a28,
                            Pointer, data_104873f8, data_10495dd4, data_10343a18,
                            Pointer, data_10486300, data_10495dac, data_10343a08);

extern "C" bool fn_0396455c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
