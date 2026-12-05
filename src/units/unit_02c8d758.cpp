#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c8cbcc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c8cc20(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02c8cc28(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" unsigned char data_101ceb04[];

extern "C" unsigned char data_101ceb10[];

extern "C" unsigned char data_101ceb24[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" void fn_02c8d6c4(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101ceb10;
            key.string = (const char*)data_101ceb04;
            key_ref = &key;
            fn_030e9be0(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030e9be0(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101ceb24;
    }
    last_ref = key_ref;
    fn_030e9be0(self, (char*)self + 28, last_ref);
}

extern "C" bool fn_02c8d980(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02c8d98c(void* p) { return false; }

extern "C" bool fn_02c8d994(void* p) { return false; }

extern "C" bool fn_02c8d99c(void* p) { return true; }

extern "C" bool fn_02c8d9a4(void* p) { return true; }

extern "C" bool fn_02c8d9ac(void* p) { return false; }

extern "C" bool fn_02c8d9b4(void* p) { return false; }

extern "C" bool fn_02c8d9bc(void* p) { return true; }

extern "C" void* fn_02c8d9c8(void*, void*) { return 0; }

extern "C" int fn_02c8d9d0(const void*) { return 0; }

extern "C" bool fn_02c8d9d8(void* p) { return true; }

extern "C" void* fn_02c8d9e0(const void*) { return 0; }

extern "C" bool fn_02c8d9e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c8d9fc(void*) {}

extern "C" void* fn_02c8da00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c8da08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fe68, data_10490edc, data_101ceab0, Pointer,
                            data_1048999c, data_104899a0, data_101ceaa0, Pointer, data_10487130,
                            data_10487158, data_101cea80, Token, data_10485ed4, data_10486d3c,
                            data_101cea70, Token, data_10485ed0, data_10486d38, data_101cea60);

extern "C" bool fn_02c8da10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
