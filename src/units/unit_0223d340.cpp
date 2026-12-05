#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_021eadec(void* object, unsigned flags);

extern "C" void fn_0223d0d8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_021eadec, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_1005f0b4[];

extern "C" unsigned char data_1005f0bc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021eb0e8(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_0223d2c4(void* self) {
    SafeString key;
    if (true) {
        fn_021eb0e8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005f0b4;
        fn_030e9aa8(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005f0bc;
    }
    fn_030ea284(self, (char*)self + 48, &key);
}

extern "C" unsigned data_104aea6c;

extern "C" float data_104aea70;

extern "C" float data_104aea74;

extern "C" unsigned data_104aea78;

extern "C" const float data_1005f0d0;

extern "C" const float data_1005f0d4;

extern "C" void fn_0223d340() {
    data_104aea6c = 0;
    data_104aea70 = data_1005f0d0;
    data_104aea74 = data_1005f0d4;
    data_104aea78 = 0x8004efu;
}

extern "C" bool fn_0223d380(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223d38c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0223d398(void* p) { return false; }

extern "C" bool fn_0223d3a0(void* p) { return false; }

extern "C" bool fn_0223d3a8(void* p) { return true; }

extern "C" bool fn_0223d3b0(void* p) { return false; }

extern "C" bool fn_0223d3b8(void* p) { return false; }

extern "C" bool fn_0223d3c0(void* p) { return true; }

extern "C" void* fn_0223d3cc(void*, void*) { return 0; }

extern "C" int fn_0223d3d4(const void*) { return 0; }

extern "C" bool fn_0223d3dc(void* p) { return true; }

extern "C" void* fn_0223d3e4(const void*) { return 0; }

extern "C" bool fn_0223d3ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223d400(void*) {}

extern "C" void* fn_0223d404(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223d40c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488f64, data_10488f68, data_1005f014, Pointer,
                            data_1048888c, data_10488890, data_1005f004, Pointer, data_10485ed4,
                            data_10486d3c, data_1005eff4, Pointer, data_10485ed0, data_10486d38,
                            data_1005efe4);

extern "C" bool fn_0223d414(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
