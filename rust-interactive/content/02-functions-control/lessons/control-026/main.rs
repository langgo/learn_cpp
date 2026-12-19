fn main() {
    let mut count = 0;
    let mut total = 0;
    for value in 1..4 {
        count += 1;
        total += value;
    }
    println!("count={} total={}", count, total);
}
