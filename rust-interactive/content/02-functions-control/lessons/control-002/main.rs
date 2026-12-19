fn difference(left: i32, right: i32) -> i32 {
    left - right
}

fn left_value() -> i32 {
    println!("left");
    9
}

fn right_value() -> i32 {
    println!("right");
    4
}

fn main() {
    println!("difference={}", difference(9, 4));
    println!("ordered={}", difference(left_value(), right_value()));
}
