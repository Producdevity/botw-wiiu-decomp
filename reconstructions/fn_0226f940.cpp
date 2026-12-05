#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104892a8, data_104892a4, data_1006848c,
                            Pointer, data_10487958, data_10487954, data_1006847c,
                            Pointer, data_10485ed4, data_10486d3c, data_1006846c,
                            Pointer, data_10485ed0, data_10486d38, data_1006845c);

extern "C" bool fn_0226f940(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
