export module reach;

struct Hidden {
    int value;
};

export Hidden make_hidden() {
    return Hidden{7};
}

export int read_hidden(Hidden value) {
    return value.value;
}
