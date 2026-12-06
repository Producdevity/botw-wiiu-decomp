#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a47d0[];

extern "C" void* fn_032b0cd4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a47d0;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_03392224(void*);

extern "C" void fn_0339227c(void*);

namespace {
struct ValueNonzeroGate {
    char unknown_0[0x10];
    s32* value;
};
} // namespace

extern "C" s32 fn_032b0d40(void* object) {
    if (*static_cast<ValueNonzeroGate*>(object)->value != 0) {
        fn_0339227c(object);
        return 1;
    }
    fn_03392224(0);
    return 1;
}

extern "C" bool fn_032b0eec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b0f30(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b0f3c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b0f48(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b0f54(void*) { return false; }

extern "C" bool fn_032b0f5c(void*) { return false; }

extern "C" bool fn_032b0f64(void*, void*) { return true; }

extern "C" void fn_032b0f70(void*) {}

extern "C" bool fn_032b0f74(void* p) { return false; }

extern "C" bool fn_032b0f7c(void* p) { return false; }

extern "C" bool fn_032b0f84(void*) { return true; }

extern "C" void fn_032b0f8c(void*) {}

extern "C" void* fn_032b0f90(void*, void*) { return 0; }

extern "C" int fn_032b0f98(const void*) { return 0; }

extern "C" bool fn_032b0fa0(void*, void*, void*) { return true; }

extern "C" void* fn_032b0fa8(const void*) { return 0; }

extern "C" bool fn_032b0fb0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b0fc4(void*) {}

extern "C" void* fn_032b0fc8(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b1164(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd48, data_10492c60, data_102a47b4, Token,
                            data_10485ed4, data_10486d3c, data_102a47a4, Token, data_10485ed0,
                            data_10486d38, data_102a4794);

extern "C" bool fn_032b116c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b1228(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_102a4900[];

extern "C" void* fn_032b127c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a4900;
    return storage;
}

extern "C" void fn_032b12e0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032b13ac(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b13b8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b13c4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b13d0(void*) { return false; }

extern "C" bool fn_032b13d8(void*) { return false; }

extern "C" bool fn_032b13e0(void*, void*) { return true; }

extern "C" void fn_032b13ec(void*) {}

extern "C" bool fn_032b13f4(void* p) { return false; }

extern "C" bool fn_032b13fc(void* p) { return false; }

extern "C" bool fn_032b1404(void*) { return true; }

extern "C" void fn_032b140c(void*) {}

extern "C" void* fn_032b1410(void*, void*) { return 0; }

extern "C" int fn_032b1418(const void*) { return 0; }

extern "C" bool fn_032b1420(void*, void*, void*) { return true; }

extern "C" void* fn_032b1428(const void*) { return 0; }

extern "C" bool fn_032b1430(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b1444(void*) {}

extern "C" void* fn_032b1448(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b1454(void*, const void*) { return true; }

extern "C" unsigned char data_102a4a30[];

extern "C" void* fn_032b1518(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a4a30;
    return storage;
}

extern "C" void fn_032b157c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032b15d0(void*, void*) { return true; }

extern "C" void fn_032b1644(void*) {}

extern "C" bool fn_032b164c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b1658(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b1664(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b1670(void*) { return false; }

extern "C" bool fn_032b1678(void*) { return false; }

extern "C" bool fn_032b1680(void* p) { return true; }

extern "C" bool fn_032b1688(void* p) { return false; }

extern "C" bool fn_032b1690(void* p) { return false; }

extern "C" bool fn_032b1698(void*) { return true; }

extern "C" void fn_032b16a0(void*) {}

extern "C" void* fn_032b16a4(void*, void*) { return 0; }

extern "C" int fn_032b16ac(const void*) { return 0; }

extern "C" bool fn_032b16b4(void*, void*, void*) { return true; }

extern "C" void* fn_032b16bc(const void*) { return 0; }

extern "C" bool fn_032b16c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b16d8(void*) {}

extern "C" void* fn_032b16dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b16e4(void*, const void*) { return true; }

extern "C" unsigned char data_102a4b60[];

extern "C" void* fn_032b17a8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a4b60;
    return storage;
}

extern "C" void fn_032b180c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032b1860(void*, void*) { return true; }

extern "C" void fn_032b1870(void*) {}

extern "C" bool fn_032b1878(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b1884(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b1890(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b189c(void*) { return false; }

extern "C" bool fn_032b18a4(void*) { return false; }

extern "C" bool fn_032b18ac(void* p) { return true; }

extern "C" bool fn_032b18b4(void* p) { return false; }

extern "C" bool fn_032b18bc(void* p) { return false; }

extern "C" bool fn_032b18c4(void*) { return true; }

extern "C" void fn_032b18cc(void*) {}

extern "C" void* fn_032b18d0(void*, void*) { return 0; }

extern "C" int fn_032b18d8(const void*) { return 0; }

extern "C" bool fn_032b18e0(void*, void*, void*) { return true; }

extern "C" void* fn_032b18e8(const void*) { return 0; }

extern "C" bool fn_032b18f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b1904(void*) {}

extern "C" void* fn_032b1908(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b1910(void*, const void*) { return true; }

extern "C" int data_102a4d84;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_032b19d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_102a4d84;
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

extern "C" void fn_032b1a68(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_032b1d80(void* p) { return true; }

extern "C" unsigned data_1054cfd8;

extern "C" float data_1054cfdc;

extern "C" float data_1054cfe0;

extern "C" unsigned data_1054cfe4;

extern "C" const float data_102a4d7c;

extern "C" const float data_102a4d80;

extern "C" void fn_032b1ef8() {
    data_1054cfd8 = 0;
    data_1054cfdc = data_102a4d7c;
    data_1054cfe0 = data_102a4d80;
    data_1054cfe4 = 0x8004efu;
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_032b2020(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_032b20f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032b2108(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b2114(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b2120(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b212c(void* p) { return false; }

extern "C" bool fn_032b2134(void* p) { return false; }

extern "C" bool fn_032b2144(void* p) { return false; }

extern "C" bool fn_032b214c(void* p) { return false; }

extern "C" bool fn_032b2154(void* p) { return true; }

extern "C" void* fn_032b2160(void*, void*) { return 0; }

extern "C" int fn_032b2168(const void*) { return 0; }

extern "C" bool fn_032b2170(void* p) { return true; }

extern "C" void* fn_032b2178(const void*) { return 0; }

extern "C" bool fn_032b2180(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b2194(void*) {}

extern "C" void* fn_032b2198(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b2354(void*, const void*) { return true; }
