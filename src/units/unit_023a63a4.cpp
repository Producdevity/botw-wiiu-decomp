#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_023a6080(void* p) { return (char*)p + 24; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_023a6088(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_023a615c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_023a6230(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1009b498[];

extern "C" void* fn_023a6244(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1009b498;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023a62b0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023a6304(void*, void*) { return true; }

extern "C" void fn_023a6360(void*) {}

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" unsigned char data_1009b488[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023a6364(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1009b488;
    }
    fn_030e9be0(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104bf884;

extern "C" float data_104bf888;

extern "C" float data_104bf88c;

extern "C" unsigned data_104bf890;

extern "C" const float data_1009b490;

extern "C" const float data_1009b494;

extern "C" void fn_023a63a4() {
    data_104bf884 = 0;
    data_104bf888 = data_1009b490;
    data_104bf88c = data_1009b494;
    data_104bf890 = 0x8004efu;
}

extern "C" bool fn_023a63e4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023a63f0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023a63fc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023a6408(void*) { return false; }

extern "C" bool fn_023a6410(void*) { return false; }

extern "C" bool fn_023a6418(void* p) { return true; }

extern "C" bool fn_023a6420(void* p) { return false; }

extern "C" bool fn_023a6428(void* p) { return false; }

extern "C" bool fn_023a6430(void*) { return true; }

extern "C" void fn_023a6438(void*) {}

extern "C" void* fn_023a643c(void*, void*) { return 0; }

extern "C" int fn_023a6444(const void*) { return 0; }

extern "C" bool fn_023a644c(void*, void*, void*) { return true; }

extern "C" void* fn_023a6454(const void*) { return 0; }

extern "C" bool fn_023a645c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023a6470(void*) {}

extern "C" void* fn_023a6474(const void*, unsigned int) { return 0; }

extern "C" bool fn_023a647c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a4ec, data_1048a4f0, data_1009b478, Token,
                            data_10485ed4, data_10486d3c, data_1009b468, Token, data_10485ed0,
                            data_10486d38, data_1009b458);

extern "C" bool fn_023a6484(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
