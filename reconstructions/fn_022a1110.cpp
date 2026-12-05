#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104895f4, data_104895f0, data_10070644,
                            Pointer, data_10489210, data_1048920c, data_10070634,
                            Pointer, data_10487130, data_10487158, data_10070624,
                            Token, data_10485ed4, data_10486d3c, data_10070614,
                            Token, data_10485ed0, data_10486d38, data_10070604);

extern "C" bool fn_022a1110(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
