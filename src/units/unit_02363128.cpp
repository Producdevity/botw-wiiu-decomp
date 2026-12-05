#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1008fd00[];

extern "C" void* fn_02362f4c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1008fd00;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02363080(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023630d4(void* p) { return true; }

extern "C" void fn_023630dc() {}

extern "C" void fn_023630e0() {}

extern "C" void fn_023630e4() {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_1008fce0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023630e8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1008fce0;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bbdb4;

extern "C" float data_104bbdb8;

extern "C" float data_104bbdbc;

extern "C" unsigned data_104bbdc0;

extern "C" const float data_1008fcf8;

extern "C" const float data_1008fcfc;

extern "C" void fn_02363128() {
    data_104bbdb4 = 0;
    data_104bbdb8 = data_1008fcf8;
    data_104bbdbc = data_1008fcfc;
    data_104bbdc0 = 0x8004efu;
}

extern "C" bool fn_02363168(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02363174(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02363180(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236318c(void* p) { return false; }

extern "C" bool fn_02363194(void* p) { return false; }

extern "C" bool fn_0236319c(void* p) { return true; }

extern "C" bool fn_023631a4(void* p) { return false; }

extern "C" bool fn_023631ac(void* p) { return false; }

extern "C" bool fn_023631b4(void* p) { return true; }

extern "C" void* fn_023631c0(void*, void*) { return 0; }

extern "C" int fn_023631c8(const void*) { return 0; }

extern "C" bool fn_023631d0(void* p) { return true; }

extern "C" void* fn_023631d8(const void*) { return 0; }

extern "C" bool fn_023631e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023631f4(void*) {}

extern "C" void* fn_023631f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02363200(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487144, data_10487148, data_1008fcd0, Token,
                            data_10485ed4, data_10486d3c, data_1008fcb0, Token, data_10485ed0,
                            data_10486d38, data_1008fca0);

extern "C" bool fn_02363208(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
