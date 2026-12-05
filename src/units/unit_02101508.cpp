#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_10021280[];

extern "C" unsigned char data_10021288[];

extern "C" unsigned char data_10021298[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02102ec4(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_030ea084(void*, void*, void*);

extern "C" void fn_02101404(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_02102ec4(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10021280;
            fn_030e9be0(self, (char*)self + 148, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10021288;
        }
        fn_030e9aa8(self, (char*)self + 152, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10021280;
        key.string = (const char*)data_10021298;
    }
    fn_030ea084(self, (char*)self + 160, &key);
}

extern "C" bool fn_0210155c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02101568(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02101574(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02101580(void* p) { return false; }

extern "C" bool fn_02101588(void* p) { return false; }

extern "C" bool fn_02101590(void* p) { return true; }

extern "C" bool fn_02101598(void* p) { return false; }

extern "C" bool fn_021015a0(void* p) { return false; }

extern "C" bool fn_021015a8(void* p) { return true; }

extern "C" void* fn_021015b4(void*, void*) { return 0; }

extern "C" int fn_021015bc(const void*) { return 0; }

extern "C" bool fn_021015c4(void* p) { return true; }

extern "C" void* fn_021015cc(const void*) { return 0; }

extern "C" bool fn_021015d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021015e8(void*) {}

extern "C" void* fn_021015ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_021015f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10487854, data_10487858, data_10021240, Pointer,
                            data_1048784c, data_10487850, data_10021230, Pointer, data_10485ed4,
                            data_10486d3c, data_10021210, Pointer, data_10485ed0, data_10486d38,
                            data_10021200);

extern "C" bool fn_021015fc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
