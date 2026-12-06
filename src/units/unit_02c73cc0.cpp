#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c73b08(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02c73b5c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101cb0dc[];

extern "C" void* fn_02c73b64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101cb0dc;
    return storage;
}

namespace {
typedef int (*Method)(void*);

struct OwnerBracketedCall {
    void* owner;
    char unknown_4[8];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02d6b514(void*);

extern "C" void fn_02d7a7d4(void*);

extern "C" void fn_02c73c74(void* object) {
    OwnerBracketedCall* view = static_cast<OwnerBracketedCall*>(object);
    fn_02d7a7d4(view->owner);
    ((Method)view->vtable[65])(object);
    fn_02d6b514(view->owner);
}

extern "C" bool fn_02c73ee8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c73ef4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c73f00(void*) { return false; }

extern "C" bool fn_02c73f08(void*) { return false; }

extern "C" bool fn_02c73f10(void* p) { return true; }

extern "C" bool fn_02c73f18(void*, void*) { return true; }

extern "C" bool fn_02c73f24(void* p) { return false; }

extern "C" bool fn_02c73f2c(void* p) { return false; }

extern "C" bool fn_02c73f34(void*) { return true; }

extern "C" void fn_02c73f3c(void*) {}

extern "C" void* fn_02c73f40(void*, void*) { return 0; }

extern "C" int fn_02c73f48(const void*) { return 0; }

extern "C" bool fn_02c73f50(void*, void*, void*) { return true; }

extern "C" void* fn_02c73f58(const void*) { return 0; }

extern "C" bool fn_02c73f60(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c73f74(void*) {}

extern "C" void* fn_02c73f78(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c73f80(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fea4, data_10490f20, data_101cb0a8, Pointer,
                            data_1048999c, data_104899a0, data_101cb098, Pointer, data_10487130,
                            data_10487158, data_101cb088, Token, data_10485ed4, data_10486d3c,
                            data_101cb078, Token, data_10485ed0, data_10486d38, data_101cb068);

extern "C" bool fn_02c73f88(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
