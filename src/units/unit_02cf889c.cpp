#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf8360(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cf83b4(const unsigned char*) { return false; }

extern "C" void fn_02cf83bc(void*) {}

extern "C" void fn_0344e908(float);

extern "C" void* fn_037966a8(void*);

namespace {
struct Inner {
    char unknown_0[0x12B8];
    float value;
};
} // namespace

extern "C" void fn_02cf87c4(void** handle) {
    if (fn_037966a8(*handle) != 0) {
        fn_0344e908(((Inner*)*handle)->value);
    }
}

extern "C" unsigned char data_101dd4f4[];

extern "C" unsigned char data_101dd500[];

extern "C" unsigned char data_101dd50c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02cf8808(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101dd500;
            key.string = (const char*)data_101dd4f4;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101dd50c;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02cf8ac4(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cf8ad0(void* p) { return false; }

extern "C" bool fn_02cf8ad8(void* p) { return false; }

extern "C" bool fn_02cf8ae0(void* p) { return true; }

extern "C" bool fn_02cf8ae8(void* p) { return true; }

extern "C" bool fn_02cf8af0(void* p) { return false; }

extern "C" bool fn_02cf8af8(void* p) { return false; }

extern "C" bool fn_02cf8b00(void* p) { return true; }

extern "C" void* fn_02cf8b0c(void*, void*) { return 0; }

extern "C" int fn_02cf8b14(const void*) { return 0; }

extern "C" bool fn_02cf8b1c(void* p) { return true; }

extern "C" void* fn_02cf8b24(const void*) { return 0; }

extern "C" bool fn_02cf8b2c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf8b40(void*) {}

extern "C" void* fn_02cf8b44(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf8b4c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900c8, data_1049116c, data_101dd4c0, Pointer,
                            data_1048999c, data_104899a0, data_101dd4b0, Pointer, data_10487130,
                            data_10487158, data_101dd4a0, Token, data_10485ed4, data_10486d3c,
                            data_101dd490, Token, data_10485ed0, data_10486d38, data_101dd480);

extern "C" bool fn_02cf8b54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
