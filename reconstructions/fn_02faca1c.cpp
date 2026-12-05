#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104915f0, data_104920e8, data_1023fe7c,
                            Pointer, data_10486708, data_10486fec, data_1023fe6c,
                            Pointer, data_10486700, data_10486f80, data_1023fe5c,
                            Token, data_104866fc, data_10486f7c, data_1023fe4c,
                            Token, data_104866f8, data_10486f78, data_1023fe0c);

extern "C" bool fn_02faca1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
