#include "botw/virtual_callback_forwarding.h"
#include "botw/lookup_payload.h"
#include "botw/runtime_type_chain.h"
#include "botw/teardown.h"

extern "C" bool fn_03261e0c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03261e18(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03261e24(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03261e30(void* p) { return false; }

extern "C" bool fn_03261e38(void* p) { return false; }

extern "C" bool fn_03261e40(void* p) { return true; }

extern "C" bool fn_03261e48(void* p) { return true; }

extern "C" bool fn_03261e50(void* p) { return false; }

extern "C" bool fn_03261e58(void* p) { return false; }

extern "C" bool fn_03261e60(void* p) { return true; }

extern "C" void* fn_03261e6c(void*, void*) { return 0; }

extern "C" int fn_03261e74(const void*) { return 0; }

extern "C" bool fn_03261e7c(void* p) { return true; }

extern "C" void* fn_03261e84(const void*) { return 0; }

extern "C" bool fn_03261e8c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03261ea0(void*) {}

extern "C" void* fn_03261ea4(const void*, unsigned int) { return 0; }

extern "C" bool fn_03261eac(void*, const void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10299cac[];

extern "C" void* fn_03261eb4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10299cac;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned char*)((char*)storage + 28) = 1;
    return storage;
}

extern "C" bool fn_03262364(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032623a8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_032623ec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032623f8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03262404(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03262410(void*) { return false; }

extern "C" bool fn_03262418(void*) { return false; }

extern "C" bool fn_03262420(void*, void*) { return true; }

extern "C" void fn_0326242c(void*) {}

extern "C" bool fn_03262430(void* p) { return false; }

extern "C" bool fn_03262438(void* p) { return false; }

extern "C" bool fn_03262440(void*) { return true; }

extern "C" void fn_03262448(void*) {}

extern "C" void* fn_0326244c(void*, void*) { return 0; }

extern "C" int fn_03262454(const void*) { return 0; }

extern "C" bool fn_0326245c(void*, void*, void*) { return true; }

extern "C" void* fn_03262464(const void*) { return 0; }

extern "C" bool fn_0326246c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03262480(void*) {}

extern "C" void* fn_03262484(const void*, unsigned int) { return 0; }

extern "C" bool fn_032627b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fcbc, data_10492904, data_10299c80, Token,
                            data_10485ed4, data_10486d3c, data_10299c70, Token, data_10485ed0,
                            data_10486d38, data_10299c60);

extern "C" bool fn_032627b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03262874(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10299e04[];

extern "C" void* fn_032628c8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10299e04;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    *(unsigned char*)((char*)storage + 32) = 1;
    return storage;
}

extern "C" bool fn_03262eb8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_03262efc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_03262f40(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03262f84(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03262f90(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03262f9c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03262fa8(void*) { return false; }

extern "C" bool fn_03262fb0(void*) { return false; }

extern "C" bool fn_03262fb8(void*, void*) { return true; }

extern "C" void fn_03262fc4(void*) {}

extern "C" bool fn_03262fc8(void* p) { return false; }

extern "C" bool fn_03262fd0(void* p) { return false; }

extern "C" bool fn_03262fd8(void*) { return true; }

extern "C" void fn_03262fe0(void*) {}

extern "C" void* fn_03262fe4(void*, void*) { return 0; }

extern "C" int fn_03262fec(const void*) { return 0; }

extern "C" bool fn_03262ff4(void*, void*, void*) { return true; }

extern "C" void* fn_03262ffc(const void*) { return 0; }

extern "C" bool fn_03263004(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03263018(void*) {}

extern "C" void* fn_0326301c(const void*, unsigned int) { return 0; }

extern "C" bool fn_032634d8(void*, const void*) { return true; }

extern "C" void fn_0326359c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_10299f68[];

extern "C" void* fn_032635f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_10299f68;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" unsigned data_1054c8f0;

extern "C" float data_1054c8f4;

extern "C" float data_1054c8f8;

extern "C" unsigned data_1054c8fc;

extern "C" const float data_10299f60;

extern "C" const float data_10299f64;

extern "C" void fn_03263bdc() {
    data_1054c8f0 = 0;
    data_1054c8f4 = data_10299f60;
    data_1054c8f8 = data_10299f64;
    data_1054c8fc = 0x8004efu;
}

extern "C" bool fn_03263c1c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_03263c60(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_03263ca4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03263ce8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03263cf4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03263d00(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03263d0c(void*) { return false; }

extern "C" bool fn_03263d14(void* p) { return true; }

extern "C" bool fn_03263d1c(void*, void*) { return true; }

extern "C" void fn_03263d24(void*) {}

extern "C" bool fn_03263d28(void* p) { return false; }

extern "C" bool fn_03263d30(void*) { return true; }

extern "C" void* fn_03263d38(void*, void*) { return 0; }

extern "C" int fn_03263d40(const void*) { return 0; }

extern "C" bool fn_03263d48(void*, void*, void*) { return true; }

extern "C" void* fn_03263d50(const void*) { return 0; }

extern "C" bool fn_03263d58(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03263d6c(void*) {}

extern "C" void* fn_03263d70(const void*, unsigned int) { return 0; }

extern "C" bool fn_0326422c(void*, const void*) { return true; }
