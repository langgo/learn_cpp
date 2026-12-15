#ifndef CPP_INTERACTIVE_PRIVATE_RESULT_TYPE_STORE_HPP
#define CPP_INTERACTIVE_PRIVATE_RESULT_TYPE_STORE_HPP

class Store {
    struct Ticket {
        int code;
    };

  public:
    static Ticket issue();
};

#endif
