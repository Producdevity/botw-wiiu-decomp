#include "botw/runtime_type_chain.h"

extern "C" bool fn_033041f4(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104868a0, data_1048689c, data_102acbf4, Token,
                            data_10485cd8, data_10485cdc, data_102acbd4, Token, data_10485cd0,
                            data_10485cd4, data_102acbc4);

extern "C" bool fn_03304224(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_033042e0(void* p) { return true; }

extern "C" bool fn_03304390(void* p) { return false; }

extern "C" const float data_102acc5c;

extern "C" float fn_033043d4(void* p) { return data_102acc5c; }

extern "C" bool fn_033043e0(void* p) { return false; }

extern "C" bool fn_033043e8(void* p) { return false; }

extern "C" bool fn_033043f8(void* p) { return false; }

extern "C" bool fn_03304400(void* p) { return false; }
