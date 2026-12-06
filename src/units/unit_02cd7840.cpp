#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cd75f8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cd764c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d8cb8[];

extern "C" void* fn_02cd7654(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d8cb8;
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

extern "C" void fn_02cd7780(void* object) {
    OwnerBracketedCall* view = static_cast<OwnerBracketedCall*>(object);
    fn_02d7a7d4(view->owner);
    ((Method)view->vtable[65])(object);
    fn_02d6b514(view->owner);
}

extern "C" bool fn_02cd7a68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cd7a74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cd7a80(void*) { return false; }

extern "C" bool fn_02cd7a88(void*) { return false; }

extern "C" bool fn_02cd7a90(void* p) { return true; }

extern "C" bool fn_02cd7a98(void*, void*) { return true; }

extern "C" bool fn_02cd7aa4(void* p) { return false; }

extern "C" bool fn_02cd7aac(void* p) { return false; }

extern "C" bool fn_02cd7ab4(void*) { return true; }

extern "C" void fn_02cd7abc(void*) {}

extern "C" void* fn_02cd7ac0(void*, void*) { return 0; }

extern "C" int fn_02cd7ac8(const void*) { return 0; }

extern "C" bool fn_02cd7ad0(void*, void*, void*) { return true; }

extern "C" void* fn_02cd7ad8(const void*) { return 0; }

extern "C" bool fn_02cd7ae0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cd7af4(void*) {}

extern "C" void* fn_02cd7af8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cd7b00(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490030, data_104910cc, data_101d8c84, Pointer,
                            data_1048999c, data_104899a0, data_101d8c74, Pointer, data_10487130,
                            data_10487158, data_101d8c64, Token, data_10485ed4, data_10486d3c,
                            data_101d8c54, Token, data_10485ed0, data_10486d38, data_101d8c44);

extern "C" bool fn_02cd7b08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
