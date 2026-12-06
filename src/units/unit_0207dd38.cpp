#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1000e530[];

extern "C" void* fn_0207dbec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1000e530;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0207dc58(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" void fn_02b50a38(unsigned char value, int id);

extern "C" void fn_030ea2cc(void* object);

namespace {
struct IdValueFlagsRecord {
    int id;
    char unknown_4[7];
    unsigned char flags;
    char unknown_c[4];
    unsigned char* value;
};
} // namespace

extern "C" void fn_0207dcac(void* object) {
    IdValueFlagsRecord* self = static_cast<IdValueFlagsRecord*>(object);
    fn_02b50a38(*self->value, self->id);
    self->flags |= 4;
    fn_030ea2cc(object);
}

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" unsigned char data_1000e518[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0207dcf8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1000e518;
    }
    fn_030e9d18(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049b9a4;

extern "C" float data_1049b9a8;

extern "C" float data_1049b9ac;

extern "C" unsigned data_1049b9b0;

extern "C" const float data_1000e528;

extern "C" const float data_1000e52c;

extern "C" void fn_0207dd38() {
    data_1049b9a4 = 0;
    data_1049b9a8 = data_1000e528;
    data_1049b9ac = data_1000e52c;
    data_1049b9b0 = 0x8004efu;
}

extern "C" bool fn_0207dd78(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0207dd84(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0207dd90(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0207dd9c(void*) { return false; }

extern "C" bool fn_0207dda4(void*) { return false; }

extern "C" bool fn_0207ddac(void* p) { return true; }

extern "C" bool fn_0207ddb4(void*, void*) { return true; }

extern "C" void fn_0207ddbc(void*) {}

extern "C" bool fn_0207ddc0(void* p) { return false; }

extern "C" bool fn_0207ddc8(void* p) { return false; }

extern "C" bool fn_0207ddd0(void*) { return true; }

extern "C" void fn_0207ddd8(void*) {}

extern "C" void* fn_0207dddc(void*, void*) { return 0; }

extern "C" int fn_0207dde4(const void*) { return 0; }

extern "C" bool fn_0207ddec(void*, void*, void*) { return true; }

extern "C" void* fn_0207ddf4(const void*) { return 0; }

extern "C" bool fn_0207ddfc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0207de10(void*) {}

extern "C" void* fn_0207de14(const void*, unsigned int) { return 0; }

extern "C" bool fn_0207de20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486fa8, data_10486fac, data_1000e508, Token,
                            data_10485ed4, data_10486d3c, data_1000e4f8, Token, data_10485ed0,
                            data_10486d38, data_1000e4e8);

extern "C" bool fn_0207de28(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
