#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02314ef0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02314f04(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02314fd8(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_023150ac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_023150c0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100834e8[];

extern "C" void* fn_02315100(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_100834e8;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0231516c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_023151c0(void*, void*) { return true; }

extern "C" void fn_02315624(void*) {}

extern "C" bool fn_02315854(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02315860(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0231586c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02315878(void*) { return false; }

extern "C" bool fn_02315880(void*) { return false; }

extern "C" bool fn_02315888(void* p) { return true; }

extern "C" bool fn_02315890(void* p) { return false; }

extern "C" bool fn_02315898(void* p) { return false; }

extern "C" bool fn_023158a0(void*) { return true; }

extern "C" void fn_023158a8(void*) {}

extern "C" void* fn_023158ac(void*, void*) { return 0; }

extern "C" int fn_023158b4(const void*) { return 0; }

extern "C" bool fn_023158bc(void*, void*, void*) { return true; }

extern "C" void* fn_023158c4(const void*) { return 0; }

extern "C" bool fn_023158cc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023158e0(void*) {}

extern "C" void* fn_023158e4(const void*, unsigned int) { return 0; }

extern "C" bool fn_023158ec(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489d00, data_10489d04, data_10083450, Token,
                            data_10485ed4, data_10486d3c, data_10083440, Token, data_10485ed0,
                            data_10486d38, data_10083430);

extern "C" bool fn_023158f4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
