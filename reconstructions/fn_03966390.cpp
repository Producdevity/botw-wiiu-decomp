#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487438, data_1049735c, data_103446c8,
                            Pointer, data_10487404, data_1049667c, data_10344650,
                            Pointer, data_104873f8, data_10495dd4, data_10344640,
                            Pointer, data_10486300, data_10495dac, data_10344630);

extern "C" bool fn_03966390(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
