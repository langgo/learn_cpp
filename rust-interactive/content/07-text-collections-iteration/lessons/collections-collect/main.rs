fn main() {
    let values = [3, 1, 3];
    let vector: Vec<i32> = values.into_iter().collect();
    println!("vector={vector:?}");
}
