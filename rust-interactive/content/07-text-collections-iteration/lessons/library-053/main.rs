fn main() {
    let left = [10, 20, 30];
    let right = ["a", "b"];
    let pairs: Vec<(i32, &str)> = left.into_iter().zip(right).collect();
    println!("pairs={pairs:?}");
}
