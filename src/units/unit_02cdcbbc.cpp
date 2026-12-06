#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cdc9c4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char fn_02cdca18(void* p) { return *((unsigned char*)p + 16); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02c6430c(void*, const void*);

extern "C" unsigned char data_101d97a4[];

extern "C" void* fn_02cdca20(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02c6430c(storage, a);
    *(const void**)((char*)storage + 12) = data_101d97a4;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

namespace {
struct Owner {
    char unknown_0[0x900];
    unsigned char flag_900;
};
} // namespace

extern "C" bool fn_02d4dfb0(void* owner);

extern "C" void fn_02d6b514(void* owner);

extern "C" void fn_02cdcb38(void** object) {
    void* owner = *object;
    if (((Owner*)owner)->flag_900 != 0) {
        fn_02d4dfb0(owner);
    }
    fn_02d6b514(*object);
}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_101d9784[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02cdcb7c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d9784;
    }
    fn_030e9be0(self, (char*)self + 20, &key);
}

extern "C" bool fn_02cdcde4(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cdcdf0(void*) { return false; }

extern "C" bool fn_02cdcdf8(void*) { return false; }

extern "C" bool fn_02cdce00(void* p) { return true; }

extern "C" bool fn_02cdce08(void*, void*) { return true; }

extern "C" bool fn_02cdce10(void* p) { return false; }

extern "C" bool fn_02cdce18(void* p) { return false; }

extern "C" bool fn_02cdce20(void*) { return true; }

extern "C" void fn_02cdce28(void*) {}

extern "C" void* fn_02cdce2c(void*, void*) { return 0; }

extern "C" int fn_02cdce34(const void*) { return 0; }

extern "C" bool fn_02cdce3c(void*, void*, void*) { return true; }

extern "C" void* fn_02cdce44(const void*) { return 0; }

extern "C" bool fn_02cdce4c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cdce60(void*) {}

extern "C" void* fn_02cdce64(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cdce6c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10490048, data_104910e4, data_101d9764, Pointer,
                            data_1048999c, data_104899a0, data_101d9754, Pointer, data_10487130,
                            data_10487158, data_101d9744, Token, data_10485ed4, data_10486d3c,
                            data_101d9734, Token, data_10485ed0, data_10486d38, data_101d9724);

extern "C" bool fn_02cdce74(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
