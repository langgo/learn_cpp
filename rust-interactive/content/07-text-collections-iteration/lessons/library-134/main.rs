fn main() {
    let mut data = [1, 2, 3, 4, 5, 6, 7];
    let mut sums = Vec::new();
    for chunk in data.chunks_mut(3) {
        let sum: i32 = chunk.iter().copied().sum();
        for value in chunk.iter_mut() {
            *value *= 2;
        }
        sums.push(sum);
    }
    println!("sums={sums:?} data={data:?}");
    let mut empty: [i32; 0] = [];
    println!("empty_chunks={}", empty.chunks_mut(2).count());
}
