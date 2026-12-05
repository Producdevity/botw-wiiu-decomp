#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104898bc, data_104898c0, data_10076ee0,
                            Pointer, data_1048710c, data_10487110, data_10076ed0,
                            Pointer, data_10487104, data_10487108, data_10076ec0,
                            Token, data_10485ed4, data_10486d3c, data_10076eb0,
                            Token, data_10485ed0, data_10486d38, data_10076ea0);

extern "C" bool fn_022ce584(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
