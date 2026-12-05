#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cbd0, data_1048cbd4, data_101254bc,
                            Pointer, data_1048cbc8, data_1048cbcc, data_101254ac,
                            Pointer, data_1048cbc0, data_1048cbc4, data_1012549c,
                            Token, data_10485ed8, data_10486e88, data_1012548c,
                            Token, data_10485ed0, data_10486d38, data_1012547c);

extern "C" bool fn_027592c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
