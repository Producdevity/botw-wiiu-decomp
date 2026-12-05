#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487434, data_10497364, data_10344880,
                            Pointer, data_10487410, data_10497360, data_10344870,
                            Pointer, data_10487404, data_1049667c, data_10344860,
                            Token, data_104873f8, data_10495dd4, data_10344850,
                            Token, data_10486300, data_10495dac, data_10344840);

extern "C" bool fn_03966cfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
