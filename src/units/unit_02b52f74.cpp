#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0312a6d0(void* object, unsigned flags);

extern "C" void fn_02b52bd8(void* object, unsigned flags) {
    teardown::destroy<fn_0312a6d0, 0, 0>(object, flags);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104872e0, data_104872e4, data_101af250, Token,
                            data_10485e9c, data_10486518, data_101af240, Token, data_10485e98,
                            data_1048652c, data_101af230);

extern "C" bool fn_02b52cfc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_02b52db8(void* object) {
    *(int*)((char*)object + 12) = *(int*)((char*)object + 8);
}

extern "C" void fn_02b52dc4(void* object) { *(float*)((char*)object + 4) = *(float*)object; }
