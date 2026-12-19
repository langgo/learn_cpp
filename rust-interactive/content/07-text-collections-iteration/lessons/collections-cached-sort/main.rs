fn main() {
    let mut labels = [(" B ", 1), ("b", 2), ("a", 3)];
    let mut calls = [0_u32; 4];
    labels.sort_by_cached_key(|&(name, id)| {
        calls[id] += 1;
        name.trim().to_ascii_lowercase()
    });
    println!("cached={:?} once={}", labels.map(|(_, id)| id), calls.iter().all(|&n| n <= 1));

}
