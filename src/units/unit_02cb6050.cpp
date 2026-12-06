#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cb303c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cb3090(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02cb309c(void* storage) {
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

extern "C" unsigned char data_101d4af8[];

extern "C" unsigned char data_101d4ad4[];

extern "C" unsigned char data_101d4b04[];

extern "C" unsigned char data_101d4b14[];

extern "C" unsigned char data_101d4ae8[];

extern "C" unsigned char data_101d4b28[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct PlayerMove {
    unsigned char unknown_0[20];
    void* params[6];
};

extern "C" void fn_02cb5f5c(PlayerMove* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101d4af8;
    if (true) {
        fn_030e9be0(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4ad4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4b04;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4b14;
    }
    if (true) {
        fn_030e9be0(self, &self->params[3], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4ae8;
    }
    if (true) {
        fn_030e9be0(self, &self->params[4], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4b28;
    }
    fn_030e9be0(self, &self->params[5], &key);
}

extern "C" bool fn_02cb6278(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cb6284(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cb6290(void* p) { return false; }

extern "C" bool fn_02cb6298(void* p) { return false; }

extern "C" bool fn_02cb62a0(void* p) { return true; }

extern "C" bool fn_02cb62a8(void* p) { return true; }

extern "C" bool fn_02cb62b0(void* p) { return false; }

extern "C" bool fn_02cb62b8(void* p) { return false; }

extern "C" bool fn_02cb62c0(void* p) { return true; }

extern "C" void* fn_02cb62cc(void*, void*) { return 0; }

extern "C" int fn_02cb62d4(const void*) { return 0; }

extern "C" bool fn_02cb62dc(void* p) { return true; }

extern "C" void* fn_02cb62e4(const void*) { return 0; }

extern "C" bool fn_02cb62ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb6300(void*) {}

extern "C" void* fn_02cb6304(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb630c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ffbc, data_1049105c, data_101d49e8, Pointer,
                            data_1048999c, data_104899a0, data_101d49d8, Pointer, data_10487130,
                            data_10487158, data_101d49b8, Token, data_10485ed4, data_10486d3c,
                            data_101d49a8, Token, data_10485ed0, data_10486d38, data_101d4998);

extern "C" bool fn_02cb6314(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
