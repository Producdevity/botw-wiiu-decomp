#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_02118e94(void* object) {
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_10026008[];

extern "C" unsigned char data_10025ffc[];

extern "C" unsigned char data_10026014[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9db4(const void*, void*, const void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_02118ee8(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_10025ffc;
            key.string = (const char*)data_10026008;
            key_ref = &key;
            fn_030e9db4(self, (char*)self + 16, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9c7c(self, (char*)self + 20, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10026014;
    }
    last_ref = key_ref;
    fn_030e9c7c(self, (char*)self + 24, last_ref);
}

extern "C" bool fn_02118fd0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02118fdc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02118fe8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02118ff4(void* p) { return false; }

extern "C" bool fn_02118ffc(void* p) { return false; }

extern "C" bool fn_02119004(void* p) { return true; }

extern "C" bool fn_0211900c(void* p) { return true; }

extern "C" bool fn_02119014(void* p) { return false; }

extern "C" bool fn_0211901c(void* p) { return false; }

extern "C" bool fn_02119024(void* p) { return true; }

extern "C" void* fn_02119030(void*, void*) { return 0; }

extern "C" int fn_02119038(const void*) { return 0; }

extern "C" bool fn_02119040(void* p) { return true; }

extern "C" void* fn_02119048(const void*) { return 0; }

extern "C" bool fn_02119050(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02119064(void*) {}

extern "C" void* fn_02119068(const void*, unsigned int) { return 0; }

extern "C" bool fn_02119070(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487a28, data_10487a2c, data_10025fec, Pointer,
                            data_10487130, data_10487158, data_10025fdc, Pointer, data_10485ed4,
                            data_10486d3c, data_10025fcc, Pointer, data_10485ed0, data_10486d38,
                            data_10025fbc);

extern "C" bool fn_02119078(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
