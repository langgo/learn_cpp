fn main() {
    let left = [1, 2, 3, 4];
    let right = [1, 9, 3, 4];
    let mut a = left.iter().copied();
    let mut b = right.iter().copied();
    println!("eq different = {}", a.by_ref().eq(b.by_ref()));
    println!("left remaining = {:?}", a.collect::<Vec<_>>());
    println!("right remaining = {:?}", b.collect::<Vec<_>>());

    let c = [1, 2, 3];
    let d = [1, 2, 3, 4];
    println!("eq different lengths = {}", c.iter().eq(d.iter()));
    let pairs = c.iter().zip(d.iter()).count();
    println!("zip pairs = {pairs}");
}
