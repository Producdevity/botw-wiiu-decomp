#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486f8c, data_1049265c, data_10418570,
                            Pointer, data_104867c8, data_1049160c, data_10418560,
                            Pointer, data_10485eec, data_104868ec, data_10418550,
                            Pointer, data_10485ee8, data_10486a8c, data_10418540);

extern "C" bool fn_04215328(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
