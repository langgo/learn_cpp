fn main() {
    let data = [1, 2, 3, 4, 5];
    let tail_first: Vec<Vec<i32>> = data.rchunks(2).map(|c| c.to_vec()).collect();
    println!("rchunks={tail_first:?}");
    let head_first: Vec<Vec<i32>> = data.chunks(2).map(|c| c.to_vec()).collect();
    println!("chunks={head_first:?}");
    let short = [7, 8];
    let one: Vec<Vec<i32>> = short.rchunks(3).map(|c| c.to_vec()).collect();
    println!("rchunks3={one:?}");
}
