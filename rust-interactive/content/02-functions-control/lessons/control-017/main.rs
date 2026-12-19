fn main() {
    let mut attempt = 0;
    let result = loop {
        attempt += 1;
        if attempt == 3 {
            break attempt * 10;
        }
    };
    println!("result={}", result);
}
