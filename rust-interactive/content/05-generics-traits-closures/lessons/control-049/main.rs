fn main() {
    let adjust = |value: i32| -> i32 {
        if value < 0 {
            return -1;
        }
        value * 2
    };
    let first = adjust(-3);
    let second = adjust(4);
    println!("first={first} second={second}");
    println!("after");
}
