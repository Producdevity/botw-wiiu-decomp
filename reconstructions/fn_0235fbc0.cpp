#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN8(Chain,
                            Token, data_1048a0e0, data_1048a0dc, data_1008eff4,
                            Token, data_1048a0cc, data_1048a0d0, data_1008efe4,
                            Token, data_1048a0c4, data_1048a0c8, data_1008efd4,
                            Token, data_104899a4, data_104899a8, data_1008efc4,
                            Token, data_1048999c, data_104899a0, data_1008efb4,
                            Token, data_10487130, data_10487158, data_1008ef3c,
                            Pointer, data_10485ed4, data_10486d3c, data_1008ef2c,
                            Token, data_10485ed0, data_10486d38, data_1008ef1c);

extern "C" bool fn_0235fbc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
