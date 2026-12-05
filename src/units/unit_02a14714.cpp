extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02a13bf0(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a13e30(void* storage) {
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

extern "C" void fn_02a13ec8(int a0, int a1) {}

extern "C" bool fn_02a13ecc(void* p) { return true; }

extern "C" {
extern int data_10463700;
}

extern "C" int fn_02a13ed4(void) { return data_10463700; }

extern "C" int fn_02a140bc(int value, void* object) {
    return (*(int*)(*(char**)(*(char**)((char*)object + 924) + 124) + 624)) + 76;
}

extern "C" unsigned data_10502138;

extern "C" float data_1050213c;

extern "C" float data_10502140;

extern "C" unsigned data_10502144;

extern "C" const float data_101872b8;

extern "C" const float data_101872bc;

extern "C" void fn_02a14714() {
    data_10502138 = 0;
    data_1050213c = data_101872b8;
    data_10502140 = data_101872bc;
    data_10502144 = 0x8004efu;
}
