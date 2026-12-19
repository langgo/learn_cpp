fn main() {
    let mut total = 0;
    let mut bump = || {
        total += 1;
        total
    };
    println!("first={}", bump());
    println!("second={}", bump());
    println!("owner={total}");
}
