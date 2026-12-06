#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02c9b2ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02c9b300(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d1024[];

extern "C" void* fn_02c9b308(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d1024;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

namespace {
struct OwnerModeContext {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344a898(void*, void*);

extern "C" void fn_02c9c420(void* context) {
    void* state = fn_037966a8(static_cast<OwnerModeContext*>(context)->owner);
    if (state) {
        unsigned mode = 1;
        fn_0344a898(state, &mode);
    }
}

extern "C" unsigned char data_101d100c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02c9c45c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d100c;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02c9c6c4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c9c6d0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c9c6dc(void*) { return false; }

extern "C" bool fn_02c9c6e4(void*) { return false; }

extern "C" bool fn_02c9c6ec(void* p) { return true; }

extern "C" bool fn_02c9c6f4(void*, void*) { return true; }

extern "C" bool fn_02c9c6fc(void* p) { return false; }

extern "C" bool fn_02c9c704(void* p) { return false; }

extern "C" bool fn_02c9c70c(void*) { return true; }

extern "C" void fn_02c9c714(void*) {}

extern "C" void* fn_02c9c718(void*, void*) { return 0; }

extern "C" int fn_02c9c720(const void*) { return 0; }

extern "C" bool fn_02c9c728(void*, void*, void*) { return true; }

extern "C" void* fn_02c9c730(const void*) { return 0; }

extern "C" bool fn_02c9c738(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c9c74c(void*) {}

extern "C" void* fn_02c9c750(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c9c758(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048ff50, data_10490ff0, data_101d0fac, Pointer,
                            data_1048999c, data_104899a0, data_101d0f9c, Pointer, data_10487130,
                            data_10487158, data_101d0f7c, Token, data_10485ed4, data_10486d3c,
                            data_101d0f6c, Token, data_10485ed0, data_10486d38, data_101d0f5c);

extern "C" bool fn_02c9c7e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
