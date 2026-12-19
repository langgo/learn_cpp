fn main() {
    let items = ["bb", "a", "dddd", "ccc"].map(String::from);
    let (yes, no): (Vec<_>, Vec<_>) = items.into_iter()
        .partition(|s| s.len() % 2 == 0);
    println!("yes={yes:?}");
    println!("no={no:?}");
}
