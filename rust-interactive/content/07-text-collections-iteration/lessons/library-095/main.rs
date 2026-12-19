fn main() {
    let numbers: &[i32] = &[];
    let reduced = numbers.iter().copied().reduce(|acc, value| acc + value);
    let folded = numbers.iter().copied().fold(0, |acc, value| acc + value);
    println!("reduce={reduced:?}");
    println!("fold={folded}");

    let values = [2, 3, 4];
    let non_empty = values.iter().copied().reduce(|acc, value| acc + value);
    println!("non_empty={non_empty:?}");
}
