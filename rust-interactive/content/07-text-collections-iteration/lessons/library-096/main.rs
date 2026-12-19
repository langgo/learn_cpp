fn main() {
    let items = vec![("a", 5), ("b", 7), ("c", 7), ("d", 3), ("e", 3)];
    let max = items.iter().max_by_key(|(_, score)| *score).unwrap();
    let min = items.iter().min_by_key(|(_, score)| *score).unwrap();
    let reversed_max = items.iter().rev().max_by_key(|(_, score)| *score).unwrap();
    println!("max={} min={} rev_max={}", max.0, min.0, reversed_max.0);
}
