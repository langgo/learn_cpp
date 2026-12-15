#include <iostream>
import facade;

int main() {
    Token token{7};
    std::cout << token_value(token) << '\n';
}
