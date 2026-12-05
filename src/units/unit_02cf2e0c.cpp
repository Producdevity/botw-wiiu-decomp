#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cf0c38(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cf0c8c(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101dc834[];

extern "C" void* fn_02cf0c94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101dc834;
    *(unsigned char*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_02cf37d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02cf37e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02cf37f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02cf37fc(void*) { return false; }

extern "C" bool fn_02cf3804(void*) { return false; }

extern "C" bool fn_02cf380c(void* p) { return true; }

extern "C" bool fn_02cf3814(void*, void*) { return true; }

extern "C" bool fn_02cf381c(void* p) { return false; }

extern "C" bool fn_02cf3824(void*) { return true; }

extern "C" void fn_02cf382c(void*) {}

extern "C" void* fn_02cf3830(void*, void*) { return 0; }

extern "C" int fn_02cf3838(const void*) { return 0; }

extern "C" bool fn_02cf3840(void*, void*, void*) { return true; }

extern "C" void* fn_02cf3848(const void*) { return 0; }

extern "C" bool fn_02cf3850(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cf3864(void*) {}

extern "C" void* fn_02cf3868(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cf3870(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104900a8, data_1049114c, data_101dc560, Pointer,
                            data_1048999c, data_104899a0, data_101dc550, Pointer, data_10487130,
                            data_10487158, data_101dc530, Token, data_10485ed4, data_10486d3c,
                            data_101dc520, Token, data_10485ed0, data_10486d38, data_101dc510);

extern "C" bool fn_02cf3888(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
