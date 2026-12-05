#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10491930, data_10491934, data_10250d9c,
                            Pointer, data_10486708, data_10486fec, data_10250d4c,
                            Pointer, data_10486700, data_10486f80, data_10250d3c,
                            Token, data_104866fc, data_10486f7c, data_10250d2c,
                            Token, data_104866f8, data_10486f78, data_10250c1c);

extern "C" bool fn_030139bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
