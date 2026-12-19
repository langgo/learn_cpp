fn main() {
    let mut total = 0;
    for value in [2, 4, 6] {
        println!("value={}", value);
        total += value;
    }
    println!("total={}", total);
}
