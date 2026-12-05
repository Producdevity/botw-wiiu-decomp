#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489a04, data_10489a00, data_1007b040,
                            Pointer, data_104873cc, data_104873d0, data_1007b030,
                            Pointer, data_104873c4, data_104873c8, data_1007b020,
                            Token, data_10485ed4, data_10486d3c, data_1007b010,
                            Token, data_10485ed0, data_10486d38, data_1007b000);

extern "C" bool fn_022edbb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
