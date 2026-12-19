fn first((value, _): (i32, i32)) -> i32 {
    value
}

fn main() {
    println!("first={}", first((7, 9)));
}
