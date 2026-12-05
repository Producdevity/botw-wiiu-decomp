#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_022c52c4(const unsigned char*) { return true; }

extern "C" bool fn_022c52d0(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c52e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_022c4680(void*, const void*);

extern "C" unsigned char data_100754e8[];

extern "C" void* fn_022c5338(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(92);
        if (!storage)
            return storage;
    }
    fn_022c4680(storage, arg);
    *(const void**)((char*)storage + 12) = data_100754e8;
    return storage;
}

extern "C" bool fn_022c5460(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c546c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c5478(void* p) { return false; }

extern "C" bool fn_022c5480(void* p) { return false; }

extern "C" bool fn_022c5488(void* p) { return true; }

extern "C" bool fn_022c5490(void* p) { return true; }

extern "C" bool fn_022c549c(void* p) { return false; }

extern "C" bool fn_022c54a4(void* p) { return false; }

extern "C" bool fn_022c54ac(void* p) { return true; }

extern "C" void* fn_022c54b8(void*, void*) { return 0; }

extern "C" int fn_022c54c0(const void*) { return 0; }

extern "C" bool fn_022c54c8(void* p) { return true; }

extern "C" void* fn_022c54d0(const void*) { return 0; }

extern "C" bool fn_022c54d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c54ec(void*) {}

extern "C" void* fn_022c54f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c54f8(void*, const void*) { return true; }

extern "C" bool fn_022c5504(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10487528, data_1048752c, data_100754cc, Pointer,
                            data_10487520, data_10487524, data_100754bc, Pointer, data_10487130,
                            data_10487158, data_100754ac, Token, data_10485ed4, data_10486d3c,
                            data_1007549c, Token, data_10485ed0, data_10486d38, data_1007548c);

extern "C" bool fn_022c5518(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
