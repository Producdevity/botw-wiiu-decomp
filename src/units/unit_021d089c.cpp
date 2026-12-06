#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021d04d8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

typedef int s32;

extern "C" int fn_021d0590(void*);

namespace {
struct Vtable0CHolder {
    unsigned char unknown_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_021d06a0(void* object) {
    void* const* vtable = static_cast<Vtable0CHolder*>(object)->vtable;
    ((s32 (*)(void*, s32))vtable[65])(object, fn_021d0590(object));
}

extern "C" unsigned char data_10046004[];

extern "C" unsigned char data_10046014[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea0cc(void*, void*, void*);

extern "C" void fn_021d06ec(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046004;
        fn_030e9d18(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10046014;
    }
    fn_030ea0cc(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104a9ef8;

extern "C" float data_104a9efc;

extern "C" float data_104a9f00;

extern "C" unsigned data_104a9f04;

extern "C" const float data_10046024;

extern "C" const float data_10046028;

extern "C" void fn_021d089c() {
    data_104a9ef8 = 0;
    data_104a9efc = data_10046024;
    data_104a9f00 = data_10046028;
    data_104a9f04 = 0x8004efu;
}

extern "C" bool fn_021d08dc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021d08e8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021d08f4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021d0900(void* p) { return false; }

extern "C" bool fn_021d0908(void* p) { return false; }

extern "C" bool fn_021d0910(void* p) { return true; }

extern "C" bool fn_021d0918(void* p) { return false; }

extern "C" bool fn_021d0920(void* p) { return true; }

extern "C" void* fn_021d092c(void*, void*) { return 0; }

extern "C" int fn_021d0934(const void*) { return 0; }

extern "C" bool fn_021d093c(void* p) { return true; }

extern "C" void* fn_021d0944(const void*) { return 0; }

extern "C" bool fn_021d094c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021d0960(void*) {}

extern "C" void* fn_021d0964(const void*, unsigned int) { return 0; }

extern "C" bool fn_021d096c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104880d8, data_104880dc, data_10045ff4, Token,
                            data_10485ed4, data_10486d3c, data_10045fe4, Token, data_10485ed0,
                            data_10486d38, data_10045fd4);

extern "C" bool fn_021d0974(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
