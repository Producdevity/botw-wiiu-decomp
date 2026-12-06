#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020be984(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_020be9d8(void* p) { return true; }

extern "C" void fn_020be9e4(void*);

extern "C" int fn_0339a0d0(void*);

namespace {
struct VtableE8Holder {
    char unknown_0[0xE8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_020beb08(void** holder) {
    if (fn_0339a0d0(*holder) != 0) {
        fn_020be9e4(holder);
        void* object = *holder;
        (reinterpret_cast<int (*)(void*)>(static_cast<VtableE8Holder*>(object)->vtable[215]))(
            object);
    }
}

extern "C" unsigned char data_100165e8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030e9ff4(void*, void*, const SafeString*);

extern "C" void fn_020beb60(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100165e8;
    }
    fn_030e9ff4(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049d4fc;

extern "C" float data_1049d500;

extern "C" float data_1049d504;

extern "C" unsigned data_1049d508;

extern "C" const float data_100165f4;

extern "C" const float data_100165f8;

extern "C" void fn_020beba0() {
    data_1049d4fc = 0;
    data_1049d500 = data_100165f4;
    data_1049d504 = data_100165f8;
    data_1049d508 = 0x8004efu;
}

extern "C" bool fn_020bebe0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020bebec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020bebf8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020bec04(void* p) { return false; }

extern "C" bool fn_020bec0c(void* p) { return false; }

extern "C" bool fn_020bec14(void* p) { return true; }

extern "C" bool fn_020bec1c(void* p) { return false; }

extern "C" bool fn_020bec24(void* p) { return false; }

extern "C" bool fn_020bec2c(void* p) { return true; }

extern "C" void* fn_020bec38(void*, void*) { return 0; }

extern "C" int fn_020bec40(const void*) { return 0; }

extern "C" bool fn_020bec48(void* p) { return true; }

extern "C" void* fn_020bec50(const void*) { return 0; }

extern "C" bool fn_020bec58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020bec6c(void*) {}

extern "C" void* fn_020bec70(const void*, unsigned int) { return 0; }

extern "C" bool fn_020bec78(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487354, data_10487358, data_100165c0, Token,
                            data_10485ed4, data_10486d3c, data_10016598, Token, data_10485ed0,
                            data_10486d38, data_10016588);

extern "C" bool fn_020bec80(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
