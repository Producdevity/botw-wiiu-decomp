#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487414, data_10497378, data_10344eac,
                            Pointer, data_10487404, data_1049667c, data_10344e9c,
                            Pointer, data_104873f8, data_10495dd4, data_10344e8c,
                            Pointer, data_10486300, data_10495dac, data_10344e7c);

extern "C" bool fn_039676b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
