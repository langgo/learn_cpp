fn main() {
    let values = [1, 2, 3, 4, 5];
    let selected = values.into_iter().filter(|number| *number % 2 == 0);
    println!("hint={:?}", selected.size_hint());
    println!("count={}", selected.count());
}
