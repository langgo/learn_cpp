fn compute(input: &str) -> i32 {
    let parsed = || -> Option<i32> { Some(input.parse::<i32>().ok()?) };
    let value = parsed();
    println!("closure={value:?}");
    value.unwrap_or(0) + 100
}

fn main() {
    println!("outer={}", compute("x"));
    println!("outer={}", compute("5"));
}
