#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02caef58(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02caefac(const unsigned char*) { return false; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02caefb8(void* storage) {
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

extern "C" void* fn_02432724(void*, const void*);

extern "C" unsigned char data_101d3ec4[];

extern "C" void* fn_02caeff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    fn_02432724(storage, arg);
    *(const void**)((char*)storage + 12) = data_101d3ec4;
    return storage;
}

extern "C" void fn_024328f0(void* object, unsigned flags);

extern "C" void fn_02caf05c(void* object, unsigned flags) {
    teardown::destroy<fn_024328f0, 0, 0>(object, flags);
}

extern "C" void fn_02d52714(void*, int, int, void*, void*, void*);

extern "C" bool fn_0378da88(void*);

extern "C" const unsigned char data_10549dd0[];

namespace {
struct Owner {
    unsigned char unknown_0[0xA5C];
    unsigned char state[1];
};

struct Request {
    Owner* owner;
    unsigned char unknown_4[0x35];
    unsigned char slot;
};
} // namespace

extern "C" void fn_02caf2c0(void* object) {
    Request* request = (Request*)object;
    if (fn_0378da88(request->owner->state) != 0) {
        Owner* owner = request->owner;
        fn_02d52714(owner, request->slot, 1, (void*)data_10549dd0, owner->state,
                    (void*)data_10549dd0);
    }
}

extern "C" bool fn_02caf544(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02caf550(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02caf55c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02caf568(void*) { return false; }

extern "C" bool fn_02caf570(void*) { return false; }

extern "C" bool fn_02caf578(void* p) { return false; }

extern "C" bool fn_02caf580(void* p) { return false; }

extern "C" bool fn_02caf588(void*) { return true; }

extern "C" void fn_02caf590(void*) {}

extern "C" void* fn_02caf594(void*, void*) { return 0; }

extern "C" int fn_02caf59c(const void*) { return 0; }

extern "C" bool fn_02caf5a4(void*, void*, void*) { return true; }

extern "C" void* fn_02caf5ac(const void*) { return 0; }

extern "C" bool fn_02caf5b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02caf5c8(void*) {}

extern "C" void* fn_02caf5cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02caf5d4(void*, const void*) { return true; }

extern "C" unsigned fn_02caf5dc(void* p) { return *(unsigned*)((char*)p + 124); }
