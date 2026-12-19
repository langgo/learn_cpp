fn main() {
    let labels = ["a", "b"];
    let out: Vec<&str> = labels.iter().copied().cycle().take(5).collect();
    println!("{}", out.join("-"));
    let empty: Vec<i32> = Vec::new();
    println!("{}", empty.iter().cycle().take(3).count());
    let one = [9];
    let skipped: Vec<i32> = one.iter().copied().cycle().skip(3).take(2).collect();
    println!("{:?}", skipped);
    let repeated: Vec<_> = labels.into_iter().enumerate().cycle().take(3).collect();
    let numbered: Vec<_> = labels.into_iter().cycle().take(3).enumerate().collect();
    println!("repeated={repeated:?} numbered={numbered:?}");
}
