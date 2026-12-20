#include <iostream>

#if defined(CPP26_USE_FACADE_MODULE)
import facade;
#else
// 网页分支给出同名接口；配套构建验证 facade 的重新导出边界。
struct Token {
    int value;
};
int token_value(Token token) {
    return token.value;
}
#endif

int main() {
    Token token{7};
    std::cout << token_value(token) << '\n';
}
