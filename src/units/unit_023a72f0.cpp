#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009bb28[];

extern "C" void* fn_023a7188(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009bb28;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a71f4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a7248(void*, void*) { return true; }

extern "C" void fn_0339a080(void* owner);

extern "C" void fn_030ea2cc(void* object);

extern "C" void fn_0339a0c4(void* owner);

namespace {
struct OwnerEnableContext {
    void* owner;
    char unknown_4[0xC];
    unsigned char* enabled;
};
} // namespace

extern "C" void fn_023a7250(void* object) {
    void* owner = static_cast<OwnerEnableContext*>(object)->owner;
    if (*static_cast<OwnerEnableContext*>(object)->enabled != 0) {
        fn_0339a080(owner);
        fn_030ea2cc(object);
        return;
    }
    fn_0339a0c4(owner);
    fn_030ea2cc(object);
}

extern "C" void fn_023a72ac(void*) {}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_1009bb18[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023a72b0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009bb18;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bf8e8;

extern "C" float data_104bf8ec;

extern "C" float data_104bf8f0;

extern "C" unsigned data_104bf8f4;

extern "C" const float data_1009bb20;

extern "C" const float data_1009bb24;

extern "C" void fn_023a72f0() {
    data_104bf8e8 = 0;
    data_104bf8ec = data_1009bb20;
    data_104bf8f0 = data_1009bb24;
    data_104bf8f4 = 0x8004efu;
}

extern "C" bool fn_023a7330(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a733c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a7348(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a7354(void*) { return false; }

extern "C" bool fn_023a735c(void*) { return false; }

extern "C" bool fn_023a7364(void* p) { return true; }

extern "C" bool fn_023a736c(void* p) { return false; }

extern "C" bool fn_023a7374(void* p) { return false; }

extern "C" bool fn_023a737c(void*) { return true; }

extern "C" void fn_023a7384(void*) {}

extern "C" void* fn_023a7388(void*, void*) { return 0; }

extern "C" int fn_023a7390(const void*) { return 0; }

extern "C" bool fn_023a7398(void*, void*, void*) { return true; }

extern "C" void* fn_023a73a0(const void*) { return 0; }

extern "C" bool fn_023a73a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a73bc(void*) {}

extern "C" void* fn_023a73c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a73c8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a51c, data_1048a520, data_1009bb08, Token,
                            data_10485ed4, data_10486d3c, data_1009baf8, Token, data_10485ed0,
                            data_10486d38, data_1009bae8);

extern "C" bool fn_023a73d0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
