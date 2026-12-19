fn main() {
    let left = [3, 1];
    let right = [2, 1];
    let joined: Vec<i32> = left.into_iter().chain(right).collect();
    println!("joined={joined:?}");
}
