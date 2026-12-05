#include "botw/ghs_intrinsics.h"

extern "C" bool fn_037b50bc(void* p) { return false; }

extern "C" bool fn_037b50c4(void* p) { return false; }

extern "C" bool fn_037b50cc(void* p) { return false; }

extern "C" bool fn_037b50d4(void* p) { return false; }

extern "C" bool fn_037b50dc(void* p) { return false; }

extern "C" bool fn_037b50e4(void* p) { return false; }

extern "C" bool fn_037b50ec(void* p) { return false; }

extern "C" bool fn_037b50f4(void* p) { return false; }

extern "C" bool fn_037b50fc(void* p) { return false; }

extern "C" bool fn_037b5104(void* p) { return false; }

extern "C" bool fn_037b510c(void* p) { return false; }

extern "C" bool fn_037b5114(void* p) { return false; }

extern "C" bool fn_037b511c(void* p) { return false; }

extern "C" bool fn_037b5124(void* p) { return false; }

extern "C" bool fn_037b512c(void* p) { return false; }

extern "C" bool fn_037b5134(void* p) { return false; }

extern "C" bool fn_037b5140(void* p) { return false; }

extern "C" void fn_037b5148(void*) {}

extern "C" void fn_037b514c(void*) {}

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_037b52b0(void* storage) {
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

extern "C" void* data_1047c2bc;

extern "C" char* data_1047c2b8;

extern "C" void fn_037b59a0() {
    if (data_1047c2bc) {
        void* p = data_1047c2bc;
        data_1047c2bc = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047c2b8) {
            void* q = (void*)data_1047c2b8;
            (*(void (**)(void*, int))(*(char**)((char*)q + 148) + 12))(q, 3);
        }
        data_1047c2b8 = 0;
    }
}

extern "C" void* data_1046ca84;

extern "C" void* data_1047ae64;

extern "C" bool fn_0310f1a0(void* table, unsigned* id, const void* key);

extern "C" void fn_035d5e7c(void* table, void** entry, unsigned id);

extern "C" void* fn_037b5d64(void* owner, void* entry, const void* key, void* a3, void* a4, int a5,
                             int a6, int a7);

extern "C" void* fn_037b5e8c(void* owner, const void* key, void* a3, void* a4, int a5, int a6,
                             int a7) {
    unsigned id;
    if (fn_0310f1a0(data_1046ca84, &id, key)) {
        void* entry;
        fn_035d5e7c(data_1047ae64, &entry, id);
        return fn_037b5d64(owner, entry, key, a3, a4, a5, a6, a7);
    }
    return 0;
}

extern "C" unsigned data_1058029c;

extern "C" float data_105802a0;

extern "C" float data_105802a4;

extern "C" unsigned data_105802a8;

extern "C" const float data_1031b55c;

extern "C" const float data_1031b554;

extern "C" void fn_037b7ae8() {
    data_1058029c = 0;
    data_105802a0 = data_1031b55c;
    data_105802a4 = data_1031b554;
    data_105802a8 = 0x8004efu;
}
