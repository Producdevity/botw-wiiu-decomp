#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cbd8, data_1048cbdc, data_10125960,
                            Pointer, data_1048cbc8, data_1048cbcc, data_10125950,
                            Pointer, data_1048cbc0, data_1048cbc4, data_10125940,
                            Token, data_10485ed8, data_10486e88, data_10125930,
                            Token, data_10485ed0, data_10486d38, data_10125920);

extern "C" bool fn_0275a0ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
