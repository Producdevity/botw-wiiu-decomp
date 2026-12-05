#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cdcfb4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cdd008(void* p) { return *((unsigned char*)p + 16); }

extern "C" void fn_02cdd010(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d9928[];

extern "C" void* fn_02cdd014(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_02c6430c(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d9928;
    return storage;
}

extern "C" bool fn_02cdda14(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cdda20(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cdda2c(void*) { return false; }

extern "C" bool fn_02cdda34(void*) { return false; }

extern "C" bool fn_02cdda3c(void* p) { return true; }

extern "C" bool fn_02cdda44(void*, void*) { return true; }

extern "C" bool fn_02cdda50(void* p) { return false; }

extern "C" bool fn_02cdda58(void* p) { return false; }

extern "C" bool fn_02cdda60(void*) { return true; }

extern "C" void fn_02cdda68(void*) {}

extern "C" void* fn_02cdda6c(void*, void*) { return 0; }

extern "C" int fn_02cdda74(const void*) { return 0; }

extern "C" bool fn_02cdda7c(void*, void*, void*) { return true; }

extern "C" void* fn_02cdda84(const void*) { return 0; }

extern "C" bool fn_02cdda8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cddaa0(void*) {}

extern "C" void* fn_02cddaa4(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cddaac(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1049004c, data_104910e8, data_101d98ec, Pointer,
                            data_1048999c, data_104899a0, data_101d98dc, Pointer, data_10487130,
                            data_10487158, data_101d98cc, Token, data_10485ed4, data_10486d3c,
                            data_101d98bc, Token, data_10485ed0, data_10486d38, data_101d98ac);

extern "C" bool fn_02cddab4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
