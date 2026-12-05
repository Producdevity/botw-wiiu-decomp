#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03114224(void* object, unsigned flags) {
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

extern "C" void* fn_03114238(void* storage) {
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

extern "C" unsigned char data_102818f0[];

extern "C" void* fn_03114278(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102818f0;
    return storage;
}

extern "C" void fn_031142dc(void* p) { *((unsigned char*)p + 11) |= 4; }

extern "C" bool fn_031142ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_031142f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03114304(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03114310(void*) { return false; }

extern "C" bool fn_03114318(void*) { return false; }

extern "C" bool fn_03114320(void* p) { return true; }

extern "C" bool fn_03114328(void*, void*) { return true; }

extern "C" bool fn_03114330(void* p) { return false; }

extern "C" bool fn_03114338(void* p) { return false; }

extern "C" bool fn_03114340(void*) { return true; }

extern "C" void fn_03114348(void*) {}

extern "C" void* fn_0311434c(void*, void*) { return 0; }

extern "C" int fn_03114354(const void*) { return 0; }

extern "C" bool fn_0311435c(void*, void*, void*) { return true; }

extern "C" void* fn_03114364(const void*) { return 0; }

extern "C" bool fn_0311436c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03114380(void*) {}

extern "C" void* fn_03114384(const void*, unsigned int) { return 0; }

extern "C" bool fn_0311438c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd0c, data_104925dc, data_102818e0, Token,
                            data_10485ed4, data_10486d3c, data_102818d0, Token, data_10485ed0,
                            data_10486d38, data_102818c0);

extern "C" bool fn_03114394(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03114458() {}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0311445c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_10281a44;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_03114278(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_031144b0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_03114278(storage, a);
    *(const void**)((char*)storage + 12) = &data_10281a44;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_03114544(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03114598(void* p) { return true; }

extern "C" unsigned data_1054b148;

extern "C" float data_1054b14c;

extern "C" float data_1054b150;

extern "C" unsigned data_1054b154;

extern "C" const float data_10281a3c;

extern "C" const float data_10281a40;

extern "C" void fn_03114600() {
    data_1054b148 = 0;
    data_1054b14c = data_10281a3c;
    data_1054b150 = data_10281a40;
    data_1054b154 = 0x8004efu;
}

extern "C" bool fn_03114640(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0311464c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03114658(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03114664(void* p) { return false; }

extern "C" bool fn_0311466c(void* p) { return false; }

extern "C" bool fn_03114674(void* p) { return true; }

extern "C" bool fn_0311467c(void* p) { return false; }

extern "C" bool fn_03114684(void* p) { return false; }

extern "C" bool fn_0311468c(void* p) { return true; }

extern "C" void* fn_03114698(void*, void*) { return 0; }

extern "C" int fn_031146a0(const void*) { return 0; }

extern "C" bool fn_031146a8(void* p) { return true; }

extern "C" void* fn_031146b0(const void*) { return 0; }

extern "C" bool fn_031146b8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_031146cc(void*) {}

extern "C" void* fn_031146d0(const void*, unsigned int) { return 0; }

extern "C" bool fn_031146d8(void*, const void*) { return true; }
