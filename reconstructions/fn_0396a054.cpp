#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487410, data_10497360, data_10345bf0,
                            Pointer, data_10487404, data_1049667c, data_10345be0,
                            Pointer, data_104873f8, data_10495dd4, data_10345bd0,
                            Pointer, data_10486300, data_10495dac, data_10345bc0);

extern "C" bool fn_0396a054(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
