#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ce15c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ce1618(const unsigned char*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101da318[];

extern "C" void* fn_02ce1620(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101da318;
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

extern "C" void fn_02ce16fc(void* object) {
    OwnerBracketedCall* view = static_cast<OwnerBracketedCall*>(object);
    fn_02d7a7d4(view->owner);
    ((Method)view->vtable[65])(object);
    fn_02d6b514(view->owner);
}

extern "C" bool fn_02ce1970(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ce197c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ce1988(void*) { return false; }

extern "C" bool fn_02ce1990(void*) { return false; }

extern "C" bool fn_02ce1998(void* p) { return true; }

extern "C" bool fn_02ce19a0(void*, void*) { return true; }

extern "C" bool fn_02ce19ac(void* p) { return false; }

extern "C" bool fn_02ce19b4(void* p) { return false; }

extern "C" bool fn_02ce19bc(void*) { return true; }

extern "C" void fn_02ce19c4(void*) {}

extern "C" void* fn_02ce19c8(void*, void*) { return 0; }

extern "C" int fn_02ce19d0(const void*) { return 0; }

extern "C" bool fn_02ce19d8(void*, void*, void*) { return true; }

extern "C" void* fn_02ce19e0(const void*) { return 0; }

extern "C" bool fn_02ce19e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ce19fc(void*) {}

extern "C" void* fn_02ce1a00(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ce1a08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490064, data_10491100, data_101da2e8, Pointer,
                            data_1048999c, data_104899a0, data_101da2d8, Pointer, data_10487130,
                            data_10487158, data_101da2c8, Token, data_10485ed4, data_10486d3c,
                            data_101da2b8, Token, data_10485ed0, data_10486d38, data_101da2a8);

extern "C" bool fn_02ce1a10(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
