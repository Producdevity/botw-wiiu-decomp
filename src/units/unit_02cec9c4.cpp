#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02cec2c0(const unsigned char*) { return false; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cec348(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02cec39c(void* p) { return true; }

namespace {
typedef int (*Method)(void*);

struct VirtualObject {
    char padding_0[0xC];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02c64378(void*);

extern "C" void fn_02cec3a4(void* object) {
    VirtualObject* view = (VirtualObject*)object;
    fn_02c64378(object);
    ((Method)view->vtable[67])(object);
    ((Method)view->vtable[69])(object);
}

extern "C" bool fn_02ced38c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02ced398(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02ced3a4(void* p) { return false; }

extern "C" bool fn_02ced3ac(void* p) { return false; }

extern "C" bool fn_02ced3b4(void* p) { return true; }

extern "C" bool fn_02ced3bc(void* p) { return false; }

extern "C" bool fn_02ced3c4(void* p) { return false; }

extern "C" bool fn_02ced3cc(void* p) { return true; }

extern "C" void* fn_02ced3d8(void*, void*) { return 0; }

extern "C" int fn_02ced3e0(const void*) { return 0; }

extern "C" bool fn_02ced3e8(void* p) { return true; }

extern "C" void* fn_02ced3f0(const void*) { return 0; }

extern "C" bool fn_02ced3f8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ced40c(void*) {}

extern "C" void* fn_02ced410(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ced418(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490090, data_10491134, data_101db7a0, Pointer,
                            data_1048999c, data_104899a0, data_101db790, Pointer, data_10487130,
                            data_10487158, data_101db780, Token, data_10485ed4, data_10486d3c,
                            data_101db770, Token, data_10485ed0, data_10486d38, data_101db760);

extern "C" bool fn_02ced420(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
