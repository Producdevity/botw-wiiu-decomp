#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048744c, data_10496654, data_10328ae8,
                            Pointer, data_10487448, data_10496658, data_10328ad8,
                            Pointer, data_104873f8, data_10495dd4, data_10328ac8,
                            Pointer, data_10486300, data_10495dac, data_10328ab8);

extern "C" bool fn_038667a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
