fn nonnegative(value: i32) -> i32 {
    if value < 0 {
        return 0;
    }
    println!("accepted={}", value);
    value
}

fn main() {
    println!("result={}", nonnegative(-3));
}
