const fn double(value: i32) -> i32 {
    value * 2
}

const ANSWER: i32 = double(3);

fn main() {
    let value = 4;
    println!("constant={}", ANSWER);
    println!("ordinary={}", double(value));
}
