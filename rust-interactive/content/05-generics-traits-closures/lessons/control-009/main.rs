fn double(value: i32) -> i32 {
    value * 2
}

fn apply(value: i32, operation: fn(i32) -> i32) -> i32 {
    operation(value)
}

fn main() {
    println!("result={}", apply(4, double));
}
