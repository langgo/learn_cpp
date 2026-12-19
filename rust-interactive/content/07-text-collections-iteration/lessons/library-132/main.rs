fn main() {
    let data = [10, 12, 15, 15, 11, 14];
    let pairs: Vec<(usize, i32, i32)> = data.windows(2).enumerate().filter(|(_, w)| w[1] > w[0]).map(|(i, w)| (i, w[0], w[1])).collect();
    println!("pairs={pairs:?} windows={}", data.windows(2).count());
    let small = [1, 2];
    println!("none={}", small.windows(3).count());
}
