#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0203c004(void* object, unsigned flags);

extern "C" void fn_0203f9f8(void* object, unsigned flags) {
    teardown::destroy<fn_0203c004, 0, 0>(object, flags);
}

extern "C" void fn_0203ff78(int value, void* object, void* other) {
    *(float*)((char*)object + 4) = (*(float*)((char*)object + 4)) + (*(float*)((char*)other + 4));
}

extern "C" void* fn_020403f8(void* p) { return static_cast<char*>(p) + 28; }

extern "C" unsigned char fn_02040400(void* p) { return *(static_cast<unsigned char*>(p) + 40); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486bbc, data_10486bec, data_10007f04, Token,
                            data_10486b60, data_10486b9c, data_10007ef4, Token, data_104868a4,
                            data_10486b30, data_10007ed4);

extern "C" bool fn_02040408(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
