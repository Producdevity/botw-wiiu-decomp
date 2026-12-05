#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1005b600[];

extern "C" void* fn_02227eec(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1005b600;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02227f58(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_02227fac(void*, void*) { return true; }

extern "C" void fn_02227fbc(void*) {}

extern "C" void fn_030ea23c(void*, void*, void*);

extern "C" unsigned char data_1005b5dc[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02227fc0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005b5dc;
    }
    fn_030ea23c(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104ae134;

extern "C" float data_104ae138;

extern "C" float data_104ae13c;

extern "C" unsigned data_104ae140;

extern "C" const float data_1005b5f8;

extern "C" const float data_1005b5fc;

extern "C" void fn_02228000() {
    data_104ae134 = 0;
    data_104ae138 = data_1005b5f8;
    data_104ae13c = data_1005b5fc;
    data_104ae140 = 0x8004efu;
}

extern "C" bool fn_02228040(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0222804c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02228058(void*) { return false; }

extern "C" bool fn_02228060(void*) { return false; }

extern "C" bool fn_02228068(void* p) { return true; }

extern "C" bool fn_02228070(void* p) { return false; }

extern "C" bool fn_02228078(void* p) { return false; }

extern "C" bool fn_02228080(void*) { return true; }

extern "C" void fn_02228088(void*) {}

extern "C" void* fn_0222808c(void*, void*) { return 0; }

extern "C" int fn_02228094(const void*) { return 0; }

extern "C" bool fn_0222809c(void*, void*, void*) { return true; }

extern "C" void* fn_022280a4(const void*) { return 0; }

extern "C" bool fn_022280ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022280c0(void*) {}

extern "C" void* fn_022280c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022280cc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488e6c, data_10488e70, data_1005b5cc, Token,
                            data_10485ed4, data_10486d3c, data_1005b5bc, Token, data_10485ed0,
                            data_10486d38, data_1005b5ac);

extern "C" bool fn_022280d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
