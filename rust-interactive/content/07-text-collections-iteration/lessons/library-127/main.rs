fn main() {
    let data = [1, 1, 2, 3, 3, 3, 4];
    let groups: Vec<Vec<i32>> = data.chunk_by(|a, b| a == b).map(|g| g.to_vec()).collect();
    println!("{groups:?}");
    let nums = [2, 4, 5, 7, 8];
    let parity: Vec<Vec<i32>> = nums.chunk_by(|a, b| a % 2 == b % 2).map(|g| g.to_vec()).collect();
    println!("{parity:?}");
}
