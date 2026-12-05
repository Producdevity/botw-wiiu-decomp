#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104916ec, data_10491e9c, data_10256c1c,
                            Pointer, data_10486708, data_10486fec, data_10256c0c,
                            Pointer, data_10486700, data_10486f80, data_10256bfc,
                            Token, data_104866fc, data_10486f7c, data_10256bec,
                            Token, data_104866f8, data_10486f78, data_10256b44);

extern "C" bool fn_030399f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
