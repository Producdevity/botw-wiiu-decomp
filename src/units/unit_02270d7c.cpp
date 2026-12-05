#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02270b88(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10068aec[];

extern "C" unsigned char data_10068b00[];

extern "C" unsigned char data_10068af4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0226c240(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_02270bdc(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_0226c240(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10068aec;
            fn_030e9b44(self, (char*)self + 52, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10068b00;
        }
        fn_030e9aa8(self, (char*)self + 56, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068aec;
        key.string = (const char*)data_10068af4;
    }
    fn_030e9aa8(self, (char*)self + 64, &key);
}

extern "C" bool fn_02270fa4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02270fb0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02270fbc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02270fc8(void* p) { return false; }

extern "C" bool fn_02270fd0(void* p) { return false; }

extern "C" bool fn_02270fd8(void* p) { return true; }

extern "C" bool fn_02270fe0(void* p) { return false; }

extern "C" bool fn_02270fe8(void* p) { return false; }

extern "C" bool fn_02270ff0(void* p) { return true; }

extern "C" void* fn_02270ffc(void*, void*) { return 0; }

extern "C" int fn_02271004(const void*) { return 0; }

extern "C" bool fn_0227100c(void* p) { return true; }

extern "C" void* fn_02271014(const void*) { return 0; }

extern "C" bool fn_0227101c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02271030(void*) {}

extern "C" void* fn_02271034(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227103c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_104892c0, data_104892c4, data_10068adc, Pointer,
                            data_10489260, data_1048925c, data_10068acc, Pointer, data_10485ed4,
                            data_10486d3c, data_10068abc, Pointer, data_10485ed0, data_10486d38,
                            data_10068aac);

extern "C" bool fn_02271044(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
