extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_0365cd28(void* storage) {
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

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03670f78(void*, void*);

extern "C" unsigned char data_103015c4[];

extern "C" void fn_0365ce80(void* self, int flags) {
    unsigned char* vtable = data_103015c4;
    if (self != 0) {
        *(unsigned char**)((char*)self + 12) = vtable;
        fn_03670f78(self, 0);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" void fn_0365df48(void* p) { *(int*)((char*)p + 84) = 8; }

extern "C" const float data_103014ec;

extern "C" void fn_0365df54(void* p) {
    *(unsigned*)((char*)p + 108) = 2;
    *(float*)((char*)p + 112) = data_103014ec;
}

extern "C" unsigned data_10558ad8;

extern "C" float data_10558adc;

extern "C" float data_10558ae0;

extern "C" unsigned data_10558ae4;

extern "C" const float data_10301554;

extern "C" const float data_10301558;

extern "C" void fn_0365df6c() {
    data_10558ad8 = 0;
    data_10558adc = data_10301554;
    data_10558ae0 = data_10301558;
    data_10558ae4 = 0x8004efu;
}
