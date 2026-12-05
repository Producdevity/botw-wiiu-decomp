#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048f548, data_10492094, data_10239744,
                            Pointer, data_10486708, data_10486fec, data_10239734,
                            Pointer, data_10486700, data_10486f80, data_10239724,
                            Token, data_104866fc, data_10486f7c, data_10239714,
                            Token, data_104866f8, data_10486f78, data_102396d4);

extern "C" bool fn_02f990cc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
