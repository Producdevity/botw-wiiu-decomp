#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1005b75c[];

extern "C" void* fn_022281a4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1005b75c;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02228214(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02228268(void*, void*) { return true; }

namespace {
struct SourceFlagGate {
    char unknown_0[0xB];
    unsigned char flags;
    char unknown_c[0x8];
    unsigned char* source;
};
} // namespace

extern "C" void fn_02228270(void* object) {
    SourceFlagGate* self = static_cast<SourceFlagGate*>(object);
    if (*self->source != 0) {
        self->flags |= 4;
    }
}

extern "C" void fn_02228294(void*) {}

extern "C" unsigned char data_1005b730[];

extern "C" unsigned char data_1005b740[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02228298(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b730;
        fn_030e9be0(self, (char*)self + 16, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b740;
    }
    fn_030e9d18(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104ae144;

extern "C" float data_104ae148;

extern "C" float data_104ae14c;

extern "C" unsigned data_104ae150;

extern "C" const float data_1005b754;

extern "C" const float data_1005b758;

extern "C" void fn_02228434() {
    data_104ae144 = 0;
    data_104ae148 = data_1005b754;
    data_104ae14c = data_1005b758;
    data_104ae150 = 0x8004efu;
}

extern "C" bool fn_02228474(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02228480(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0222848c(void*) { return false; }

extern "C" bool fn_02228494(void*) { return false; }

extern "C" bool fn_0222849c(void* p) { return true; }

extern "C" bool fn_022284a4(void* p) { return false; }

extern "C" bool fn_022284ac(void* p) { return false; }

extern "C" bool fn_022284b4(void*) { return true; }

extern "C" void fn_022284bc(void*) {}

extern "C" void* fn_022284c0(void*, void*) { return 0; }

extern "C" int fn_022284c8(const void*) { return 0; }

extern "C" bool fn_022284d0(void*, void*, void*) { return true; }

extern "C" void* fn_022284d8(const void*) { return 0; }

extern "C" bool fn_022284e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022284f4(void*) {}

extern "C" void* fn_022284f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02228500(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488e74, data_10488e78, data_1005b720, Token,
                            data_10485ed4, data_10486d3c, data_1005b710, Token, data_10485ed0,
                            data_10486d38, data_1005b700);

extern "C" bool fn_02228508(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
