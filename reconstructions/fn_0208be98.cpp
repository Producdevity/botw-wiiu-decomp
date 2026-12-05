#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487114, data_10487118, data_10010f9c,
                            Pointer, data_1048710c, data_10487110, data_10010f8c,
                            Pointer, data_10487104, data_10487108, data_10010f7c,
                            Token, data_10485ed4, data_10486d3c, data_10010f6c,
                            Token, data_10485ed0, data_10486d38, data_10010f5c);

extern "C" bool fn_0208be98(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
