fn main() {
    let mut rounds = 0;
    loop {
        let mut local = 0;
        local += 1;
        rounds += 1;
        println!("local={}", local);
        if rounds == 3 {
            break;
        }
    }
}
