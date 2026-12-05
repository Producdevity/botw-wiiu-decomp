#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104883f4, data_104883f8, data_1003f47c,
                            Pointer, data_104883ec, data_104883f0, data_1003f46c,
                            Pointer, data_10485ed4, data_10486d3c, data_1003f45c,
                            Pointer, data_10485ed0, data_10486d38, data_1003f44c);

extern "C" bool fn_021ac8c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
