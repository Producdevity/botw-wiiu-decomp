namespace {
struct InferredObject {
    unsigned char padding_0[4];
    unsigned char value;
};
} // namespace

extern "C" unsigned int fn_02b173f8(const InferredObject* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" void fn_03196444(void*, void*);

extern "C" int fn_0367a1a0(void*);

extern "C" void* data_1047be88;

extern "C" void fn_02b17548(void* object) {
    if (object != 0) {
        fn_03196444(object, (void*)fn_0367a1a0(data_1047be88));
    }
}

extern "C" unsigned data_10509ed4;

extern "C" float data_10509ed8;

extern "C" float data_10509edc;

extern "C" unsigned data_10509ee0;

extern "C" const float data_101ab818;

extern "C" const float data_101ab81c;

extern "C" void fn_02b17b3c() {
    data_10509ed4 = 0;
    data_10509ed8 = data_101ab818;
    data_10509edc = data_101ab81c;
    data_10509ee0 = 0x8004efu;
}
