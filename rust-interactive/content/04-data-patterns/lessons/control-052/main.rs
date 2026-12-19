fn main() {
    let mut total = 0;
    let mut stop = 0;
    for n in [2, 3, 4, 5, 9, 10] {
        let label = match n {
            x if x % 2 == 1 => continue,
            x if x > 8 => break,
            x => x * 10,
        };
        total += label;
        stop += 1;
    }
    println!("{total} {stop}");
}
