#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10491978, data_1049197c, data_1022a1ec,
                            Pointer, data_10485f08, data_1048b0d8, data_1022a1dc,
                            Pointer, data_10485eec, data_104868ec, data_1022a1cc,
                            Pointer, data_10485ee8, data_10486a8c, data_1022a1bc);

extern "C" bool fn_02f34dc8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
