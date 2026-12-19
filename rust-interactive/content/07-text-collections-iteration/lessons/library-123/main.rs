fn main() {
    let a = [1, 2, 3];
    let b = [1, 2, 4];
    let short = [1, 2];
    println!("cmp={:?}", a.iter().cmp(b.iter()));
    println!("prefix={:?}", short.iter().cmp(a.iter()));
    println!("eq={}", a.iter().eq([1, 2, 3].iter()));
    println!("neq={}", a.iter().eq(short.iter()));
}
