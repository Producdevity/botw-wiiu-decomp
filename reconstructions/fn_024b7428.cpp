#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104864b4, data_104864b8, data_100c5ce8,
                            Pointer, data_1048643c, data_104864b0, data_100c5cd8,
                            Pointer, data_1048624c, data_104864ac, data_100c5cb8,
                            Pointer, data_1048623c, data_104864a8, data_100c5c98);

extern "C" bool fn_024b7428(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
