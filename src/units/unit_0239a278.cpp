#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10098ae8[];

extern "C" void* fn_0239a0ec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10098ae8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0239a158(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0239a1ac(void* p) { return true; }

extern "C" void fn_030ea2cc(void*);

namespace {
struct Handlers {
    char unknown_0[0x104];
    void (*handler)(void*);
};

struct HandlerFlagsOwner {
    char unknown_0[0xB];
    unsigned char flags;
    Handlers* handlers;
    int* value;
};
} // namespace

extern "C" void fn_0239a1b4(void* self) {
    HandlerFlagsOwner* object = static_cast<HandlerFlagsOwner*>(self);
    int value = *object->value;
    void (*handler)(void*);
    if (value == 0) {
        handler = object->handlers->handler;
        handler(self);
    }
    object->flags |= 4;
    fn_030ea2cc(self);
}

extern "C" void fn_0239a214() {}

extern "C" unsigned char data_10098ad4[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0239a238(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10098ad4;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bee18;

extern "C" float data_104bee1c;

extern "C" float data_104bee20;

extern "C" unsigned data_104bee24;

extern "C" const float data_10098ae0;

extern "C" const float data_10098ae4;

extern "C" void fn_0239a278() {
    data_104bee18 = 0;
    data_104bee1c = data_10098ae0;
    data_104bee20 = data_10098ae4;
    data_104bee24 = 0x8004efu;
}

extern "C" bool fn_0239a2b8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0239a2c4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0239a2d0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0239a2dc(void* p) { return false; }

extern "C" bool fn_0239a2e4(void* p) { return false; }

extern "C" bool fn_0239a2ec(void* p) { return true; }

extern "C" bool fn_0239a2f4(void* p) { return false; }

extern "C" bool fn_0239a2fc(void* p) { return false; }

extern "C" bool fn_0239a304(void* p) { return true; }

extern "C" void* fn_0239a310(void*, void*) { return 0; }

extern "C" int fn_0239a318(const void*) { return 0; }

extern "C" bool fn_0239a320(void* p) { return true; }

extern "C" void* fn_0239a328(const void*) { return 0; }

extern "C" bool fn_0239a330(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0239a344(void*) {}

extern "C" void* fn_0239a348(const void*, unsigned int) { return 0; }

extern "C" bool fn_0239a350(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a41c, data_1048a420, data_10098ac4, Token,
                            data_10485ed4, data_10486d3c, data_10098ab4, Token, data_10485ed0,
                            data_10486d38, data_10098aa4);

extern "C" bool fn_0239a358(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
