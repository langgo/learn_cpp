fn main() {
    let mut number = 2;
    let pointer = &raw mut number;
    unsafe {
        // SAFETY: number已初始化且存活，没有同时使用的引用。
        *pointer = 4;
    }
    println!("number={number}");
}
