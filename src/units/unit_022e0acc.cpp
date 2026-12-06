#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022e0980(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_022e09d4(void* p) { return true; }

typedef float f32;

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_037924b4(void*, float);

extern "C" f32 data_10078d1c;

namespace {
struct FloatValueOwner {
    char unknown_0[0x14];
    f32 value;
};
} // namespace

extern "C" void fn_022e0a3c(void* object, f32 amount) {
    fn_037924b4(&static_cast<FloatValueOwner*>(object)->value, amount);
    if (!(static_cast<FloatValueOwner*>(object)->value > data_10078d1c)) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_10078d20[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_022e0a8c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10078d20;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104b51f0;

extern "C" float data_104b51f4;

extern "C" float data_104b51f8;

extern "C" unsigned data_104b51fc;

extern "C" const float data_10078d2c;

extern "C" const float data_10078d30;

extern "C" void fn_022e0acc() {
    data_104b51f0 = 0;
    data_104b51f4 = data_10078d2c;
    data_104b51f8 = data_10078d30;
    data_104b51fc = 0x8004efu;
}

extern "C" bool fn_022e0b0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022e0b18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022e0b24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022e0b30(void* p) { return false; }

extern "C" bool fn_022e0b38(void* p) { return false; }

extern "C" bool fn_022e0b40(void* p) { return true; }

extern "C" bool fn_022e0b48(void* p) { return false; }

extern "C" bool fn_022e0b50(void* p) { return false; }

extern "C" bool fn_022e0b58(void* p) { return true; }

extern "C" void* fn_022e0b64(void*, void*) { return 0; }

extern "C" int fn_022e0b6c(const void*) { return 0; }

extern "C" bool fn_022e0b74(void* p) { return true; }

extern "C" void* fn_022e0b7c(const void*) { return 0; }

extern "C" bool fn_022e0b84(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022e0b98(void*) {}

extern "C" void* fn_022e0b9c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e0ba4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489944, data_10489948, data_10078d04, Token,
                            data_10485ed4, data_10486d3c, data_10078cf4, Token, data_10485ed0,
                            data_10486d38, data_10078ce4);

extern "C" bool fn_022e0bac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
