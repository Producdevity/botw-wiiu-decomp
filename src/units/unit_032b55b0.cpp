#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032b4c58(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a5568[];

extern "C" void* fn_032b4cac(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_102a5568;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" bool fn_032b4f24(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_032b4f68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b4f74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b4f80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b4f8c(void*) { return false; }

extern "C" bool fn_032b4f94(void*) { return false; }

extern "C" bool fn_032b4f9c(void* p) { return true; }

extern "C" bool fn_032b4fa4(void*, void*) { return true; }

extern "C" void fn_032b4fac(void*) {}

extern "C" bool fn_032b4fb0(void* p) { return false; }

extern "C" bool fn_032b4fb8(void* p) { return false; }

extern "C" bool fn_032b4fc0(void*) { return true; }

extern "C" void fn_032b4fc8(void*) {}

extern "C" void* fn_032b4fcc(void*, void*) { return 0; }

extern "C" int fn_032b4fd4(const void*) { return 0; }

extern "C" bool fn_032b4fdc(void*, void*, void*) { return true; }

extern "C" void* fn_032b4fe4(const void*) { return 0; }

extern "C" bool fn_032b4fec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b5000(void*) {}

extern "C" void* fn_032b5004(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b519c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fd7c, data_10492c84, data_102a5540, Token,
                            data_10485ed4, data_10486d3c, data_102a5530, Token, data_10485ed0,
                            data_10486d38, data_102a5520);

extern "C" bool fn_032b51a4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_032b5260(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_102a5698[];

extern "C" void* fn_032b52b4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a5698;
    return storage;
}

extern "C" bool fn_032b5318(void*, void*) { return true; }

extern "C" void fn_032b5328(void*) {}

extern "C" bool fn_032b5330(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b533c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b5348(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b5354(void*) { return false; }

extern "C" bool fn_032b535c(void*) { return false; }

extern "C" bool fn_032b5364(void* p) { return true; }

extern "C" bool fn_032b536c(void* p) { return false; }

extern "C" bool fn_032b5374(void* p) { return false; }

extern "C" bool fn_032b537c(void*) { return true; }

extern "C" void fn_032b5384(void*) {}

extern "C" void* fn_032b5388(void*, void*) { return 0; }

extern "C" int fn_032b5390(const void*) { return 0; }

extern "C" bool fn_032b5398(void*, void*, void*) { return true; }

extern "C" void* fn_032b53a0(const void*) { return 0; }

extern "C" bool fn_032b53a8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b53bc(void*) {}

extern "C" void* fn_032b53c0(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b53c8(void*, const void*) { return true; }

extern "C" void fn_032b548c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_102a57d0[];

extern "C" void* fn_032b54e0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a57d0;
    return storage;
}

extern "C" void fn_032b5544(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032b5598(void*, void*) { return true; }

extern "C" void fn_032b55a8(void*) {}

extern "C" unsigned data_1054d008;

extern "C" float data_1054d00c;

extern "C" float data_1054d010;

extern "C" unsigned data_1054d014;

extern "C" const float data_102a57c8;

extern "C" const float data_102a57cc;

extern "C" void fn_032b55b0() {
    data_1054d008 = 0;
    data_1054d00c = data_102a57c8;
    data_1054d010 = data_102a57cc;
    data_1054d014 = 0x8004efu;
}

extern "C" bool fn_032b55f0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032b55fc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032b5608(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032b5614(void*) { return false; }

extern "C" bool fn_032b561c(void*) { return false; }

extern "C" bool fn_032b5624(void* p) { return true; }

extern "C" bool fn_032b562c(void* p) { return false; }

extern "C" bool fn_032b5634(void* p) { return false; }

extern "C" bool fn_032b563c(void*) { return true; }

extern "C" void fn_032b5644(void*) {}

extern "C" void* fn_032b5648(void*, void*) { return 0; }

extern "C" int fn_032b5650(const void*) { return 0; }

extern "C" bool fn_032b5658(void*, void*, void*) { return true; }

extern "C" void* fn_032b5660(const void*) { return 0; }

extern "C" bool fn_032b5668(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032b567c(void*) {}

extern "C" void* fn_032b5680(const void*, unsigned int) { return 0; }

extern "C" bool fn_032b5688(void*, const void*) { return true; }
