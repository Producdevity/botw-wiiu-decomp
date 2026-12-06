struct Opaque_0318ada0 {
    unsigned char unknown_0[96];
    unsigned short value;
};

extern "C" unsigned int fn_0318ada0(const Opaque_0318ada0* object) {
    return ((static_cast<unsigned int>(object->value) >> 4) & 0x1u);
}

extern "C" bool fn_0318afb4(char* self) { return (*(unsigned*)(self + 168) & 6) == 6; }

extern "C" const float data_1028bf18;

extern "C" const float data_1028bf1c;

extern "C" void fn_0318f55c(char* self, float* value) {
    float x = *value;
    if (!(x > data_1028bf18))
        return;
    if (x > data_1028bf1c)
        return;
    *(float*)(self + 112) = x;
}

extern "C" void fn_0318f588(char* self, float* value) {
    float x = *value;
    if (!(x > data_1028bf18))
        return;
    if (x > data_1028bf1c)
        return;
    *(float*)(self + 120) = x;
}
