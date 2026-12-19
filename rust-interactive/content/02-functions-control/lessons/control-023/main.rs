fn main() {
    let mut count = 3;
    let mut visits = 0;
    while count < 3 {
        visits += 1;
        count += 1;
    }
    println!("count={} visits={}", count, visits);
}
