fn main() {
    let mut count = 0;
    let mut total = 0;
    loop {
        count += 1;
        if count == 2 {
            continue;
        }
        total += count;
        if count == 3 {
            break;
        }
    }
    println!("count={} total={}", count, total);
}
