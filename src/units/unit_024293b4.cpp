#include "botw/virtual_callback_forwarding.h"
#include "botw/teardown.h"
#include "botw/lookup_payload.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02424aac(void*, const void*);

extern "C" unsigned char data_100b1e84[];

extern "C" void* fn_024281f4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(52);
        if (!storage)
            return storage;
    }
    fn_02424aac(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b1e84;
    return storage;
}

extern "C" bool fn_02428278(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02428284(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02428290(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0242829c(void*) { return false; }

extern "C" bool fn_024282a4(void*) { return false; }

extern "C" bool fn_024282ac(void* p) { return true; }

extern "C" bool fn_024282b4(void* p) { return false; }

extern "C" bool fn_024282bc(void* p) { return false; }

extern "C" bool fn_024282c4(void*) { return true; }

extern "C" void fn_024282cc(void*) {}

extern "C" void* fn_024282d0(void*, void*) { return 0; }

extern "C" int fn_024282d8(const void*) { return 0; }

extern "C" bool fn_024282e0(void*, void*, void*) { return true; }

extern "C" void* fn_024282e8(const void*) { return 0; }

extern "C" bool fn_024282f0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02428304(void*) {}

extern "C" void* fn_02428308(const void*, unsigned int) { return 0; }

extern "C" bool fn_02428310(void*, const void*) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02428498(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0242859c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_024295dc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02429620(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0242962c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02429638(void* p) { return false; }

extern "C" bool fn_02429640(void* p) { return false; }

extern "C" bool fn_02429648(void* p) { return true; }

extern "C" bool fn_02429650(void* p) { return true; }

extern "C" bool fn_02429658(void* p) { return false; }

extern "C" bool fn_02429660(void* p) { return false; }

extern "C" bool fn_02429668(void* p) { return true; }

extern "C" void* fn_02429674(void*, void*) { return 0; }

extern "C" int fn_0242967c(const void*) { return 0; }

extern "C" bool fn_02429684(void* p) { return true; }

extern "C" void* fn_0242968c(const void*) { return 0; }

extern "C" bool fn_02429694(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024296a8(void*) {}

extern "C" void* fn_024296ac(const void*, unsigned int) { return 0; }

extern "C" bool fn_02429844(void*, const void*) { return true; }
