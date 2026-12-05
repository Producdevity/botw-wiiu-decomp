#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" const float data_10067e0c;

extern "C" float fn_0226d72c(void* p) { return data_10067e0c; }

extern "C" void fn_0226cf70(void* object, unsigned flags);

extern "C" void fn_0226d7dc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0226cf70, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10067f70[];

extern "C" unsigned char data_10067f68[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0226d07c(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0226d8e4(void* self) {
    SafeString key;
    if (true) {
        fn_0226d07c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10067f70;
        fn_030e9d18(self, (char*)self + 216, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10067f68;
    }
    fn_030e9aa8(self, (char*)self + 220, &key);
}

extern "C" bool fn_0226da1c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0226da28(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0226da34(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0226da40(void* p) { return false; }

extern "C" bool fn_0226da48(void* p) { return false; }

extern "C" bool fn_0226da50(void* p) { return true; }

extern "C" bool fn_0226da58(void* p) { return false; }

extern "C" bool fn_0226da60(void* p) { return false; }

extern "C" bool fn_0226da68(void* p) { return true; }

extern "C" void* fn_0226da74(void*, void*) { return 0; }

extern "C" int fn_0226da7c(const void*) { return 0; }

extern "C" bool fn_0226da84(void* p) { return true; }

extern "C" void* fn_0226da8c(const void*) { return 0; }

extern "C" bool fn_0226da94(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0226daa8(void*) {}

extern "C" void* fn_0226daac(const void*, unsigned int) { return 0; }

extern "C" bool fn_0226dab4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048927c, data_10489280, data_10067f50, Pointer,
                            data_10489274, data_10489278, data_10067f40, Pointer, data_10485ed4,
                            data_10486d3c, data_10067f30, Pointer, data_10485ed0, data_10486d38,
                            data_10067f20);

extern "C" bool fn_0226dabc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
