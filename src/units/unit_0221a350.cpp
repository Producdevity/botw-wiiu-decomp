#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10057ebc[];

extern "C" void* fn_0221a23c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10057ebc;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221a2a0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0221a2f4(void*, void*) { return true; }

namespace {
struct OwnerFlagsRecord {
    void* owner;
    char unknown_4[7];
    unsigned char flags;
};
} // namespace

extern "C" int fn_030ea2f4(void*);

extern "C" void fn_0339a0c4(void*);

extern "C" void fn_0221a2fc(void* object) {
    OwnerFlagsRecord* view = static_cast<OwnerFlagsRecord*>(object);
    if (fn_030ea2f4(object) != 0) {
        fn_0339a0c4(view->owner);
    }
    view->flags |= 4;
}

extern "C" void fn_0221a348(void*) {}

extern "C" unsigned data_104ad3e8;

extern "C" float data_104ad3ec;

extern "C" float data_104ad3f0;

extern "C" unsigned data_104ad3f4;

extern "C" const float data_10057eb4;

extern "C" const float data_10057eb8;

extern "C" void fn_0221a350() {
    data_104ad3e8 = 0;
    data_104ad3ec = data_10057eb4;
    data_104ad3f0 = data_10057eb8;
    data_104ad3f4 = 0x8004efu;
}

extern "C" bool fn_0221a390(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0221a39c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0221a3a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0221a3b4(void*) { return false; }

extern "C" bool fn_0221a3bc(void*) { return false; }

extern "C" bool fn_0221a3c4(void* p) { return true; }

extern "C" bool fn_0221a3cc(void* p) { return false; }

extern "C" bool fn_0221a3d4(void* p) { return false; }

extern "C" bool fn_0221a3dc(void*) { return true; }

extern "C" void fn_0221a3e4(void*) {}

extern "C" void* fn_0221a3e8(void*, void*) { return 0; }

extern "C" int fn_0221a3f0(const void*) { return 0; }

extern "C" bool fn_0221a3f8(void*, void*, void*) { return true; }

extern "C" void* fn_0221a400(const void*) { return 0; }

extern "C" bool fn_0221a408(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221a41c(void*) {}

extern "C" void* fn_0221a420(const void*, unsigned int) { return 0; }

extern "C" bool fn_0221a428(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488d20, data_10488d24, data_10057ea4, Token,
                            data_10485ed4, data_10486d3c, data_10057e94, Token, data_10485ed0,
                            data_10486d38, data_10057e84);

extern "C" bool fn_0221a430(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
