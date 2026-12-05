#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009acec[];

extern "C" void* fn_023a3bb0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_1009acec;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a3c14(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a3f54(void* p) { return true; }

extern "C" void fn_023a3f5c() {}

extern "C" unsigned data_104bf83c;

extern "C" float data_104bf840;

extern "C" float data_104bf844;

extern "C" unsigned data_104bf848;

extern "C" const float data_1009ace4;

extern "C" const float data_1009ace8;

extern "C" void fn_023a3f60() {
    data_104bf83c = 0;
    data_104bf840 = data_1009ace4;
    data_104bf844 = data_1009ace8;
    data_104bf848 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023a4088(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_023a415c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_023a4170(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a417c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a4188(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a4194(void* p) { return false; }

extern "C" bool fn_023a419c(void* p) { return false; }

extern "C" bool fn_023a41ac(void* p) { return false; }

extern "C" bool fn_023a41b4(void* p) { return false; }

extern "C" bool fn_023a41bc(void* p) { return true; }

extern "C" void* fn_023a41c8(void*, void*) { return 0; }

extern "C" int fn_023a41d0(const void*) { return 0; }

extern "C" bool fn_023a41d8(void* p) { return true; }

extern "C" void* fn_023a41e0(const void*) { return 0; }

extern "C" bool fn_023a41e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a41fc(void*) {}

extern "C" void* fn_023a4200(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a420c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4cc, data_1048a4d0, data_1009abf4, Token,
                            data_10485ed4, data_10486d3c, data_1009abe4, Token, data_10485ed0,
                            data_10486d38, data_1009abd4);

extern "C" bool fn_023a4214(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
