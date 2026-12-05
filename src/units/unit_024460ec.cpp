#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0246c5f4(void*, const void*);

extern "C" unsigned char data_100b6d80[];

extern "C" void* fn_02445a88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(256);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0246c5f4(storage, a);
    *(const void**)((char*)storage + 12) = data_100b6d80;
    *(unsigned*)((char*)storage + 252) = 0;
    return storage;
}

extern "C" void fn_0246c6bc(void* object, unsigned flags);

extern "C" void fn_02445af4(void* object, unsigned flags) {
    teardown::destroy<fn_0246c6bc, 0, 0>(object, flags);
}

extern "C" unsigned data_104c79dc;

extern "C" float data_104c79e0;

extern "C" float data_104c79e4;

extern "C" unsigned data_104c79e8;

extern "C" const float data_100b6d78;

extern "C" const float data_100b6d7c;

extern "C" void fn_024460ec() {
    data_104c79dc = 0;
    data_104c79e0 = data_100b6d78;
    data_104c79e4 = data_100b6d7c;
    data_104c79e8 = 0x8004efu;
}

extern "C" bool fn_0244612c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02446170(void*) { return false; }

extern "C" bool fn_02446178(void*) { return false; }

extern "C" bool fn_02446180(void* p) { return true; }

extern "C" bool fn_02446188(void* p) { return false; }

extern "C" bool fn_02446190(void* p) { return false; }

extern "C" bool fn_02446198(void*) { return true; }

extern "C" void fn_024461a0(void*) {}

extern "C" void* fn_024461a4(void*, void*) { return 0; }

extern "C" int fn_024461ac(const void*) { return 0; }

extern "C" bool fn_024461b4(void*, void*, void*) { return true; }

extern "C" void* fn_024461bc(const void*) { return 0; }

extern "C" bool fn_024461c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_024461d8(void*) {}

extern "C" void* fn_024461dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02446374(void*, const void*) { return true; }
