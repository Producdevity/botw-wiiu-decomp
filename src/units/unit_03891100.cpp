extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03890a00(void* storage) {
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

extern "C" void* fn_03890a40(void* context) {
    if (!context)
        context = fn_0308e578(12);
    if (context) {
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 9) = 0;
        *static_cast<unsigned*>(context) = 0;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 8) = 0;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 4) = 0;
    }
    return context;
}

extern "C" void fn_03890b18(void* object) {
    *(unsigned char*)((char*)object + 8) = 0;
    *(int*)((char*)object + 4) = 0;
}

extern "C" void fn_03890b28(void* p, unsigned v) { *(unsigned*)((char*)p + 4) = v; }

extern "C" unsigned data_1058d0b8;

extern "C" float data_1058d0bc;

extern "C" float data_1058d0c0;

extern "C" unsigned data_1058d0c4;

extern "C" const float data_1032dc9c;

extern "C" const float data_1032dca0;

extern "C" void fn_03891100() {
    data_1058d0b8 = 0;
    data_1058d0bc = data_1032dc9c;
    data_1058d0c0 = data_1032dca0;
    data_1058d0c4 = 0x8004efu;
}
