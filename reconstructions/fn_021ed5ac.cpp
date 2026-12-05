#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104888dc, data_104888e0, data_1004d8d0,
                            Pointer, data_104888d4, data_104888d8, data_1004d8c0,
                            Pointer, data_104888cc, data_104888d0, data_1004d8b0,
                            Token, data_10485ed4, data_10486d3c, data_1004d8a0,
                            Token, data_10485ed0, data_10486d38, data_1004d890);

extern "C" bool fn_021ed5ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
