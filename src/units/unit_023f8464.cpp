#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100a8fe4[];

extern "C" void* fn_023f8324(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100a8fe4;
    *(unsigned char*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023f8390(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023f83e4(void*, void*) { return true; }

extern "C" void fn_023f83ec(void* p) { *((unsigned char*)p + 16) = 0; }

extern "C" void fn_03072588();

extern "C" void fn_030725e8(int);

extern "C" void fn_030727cc();

extern "C" void fn_030ea2cc(void*);

namespace {
struct InitFlagOwner {
    char unknown_0[0x10];
    unsigned char initialized;
};
} // namespace

extern "C" void fn_023f83f8(void* object) {
    if (static_cast<InitFlagOwner*>(object)->initialized != 0) {
        fn_03072588();
        fn_030727cc();
        fn_030ea2cc(object);
        return;
    }
    fn_030725e8(1);
    static_cast<InitFlagOwner*>(object)->initialized = 1;
}

extern "C" bool fn_023f8678(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023f8684(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023f8690(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023f869c(void*) { return false; }

extern "C" bool fn_023f86a4(void*) { return false; }

extern "C" bool fn_023f86ac(void* p) { return true; }

extern "C" void fn_023f86b4(void*) {}

extern "C" bool fn_023f86b8(void* p) { return false; }

extern "C" bool fn_023f86c0(void* p) { return false; }

extern "C" bool fn_023f86c8(void*) { return true; }

extern "C" void fn_023f86d0(void*) {}

extern "C" void* fn_023f86d4(void*, void*) { return 0; }

extern "C" int fn_023f86dc(const void*) { return 0; }

extern "C" bool fn_023f86e4(void*, void*, void*) { return true; }

extern "C" void* fn_023f86ec(const void*) { return 0; }

extern "C" bool fn_023f86f4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023f8708(void*) {}

extern "C" void* fn_023f870c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023f8714(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a950, data_1048a954, data_100a8fc0, Token,
                            data_10485ed4, data_10486d3c, data_100a8fb0, Token, data_10485ed0,
                            data_10486d38, data_100a8fa0);

extern "C" bool fn_023f871c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
