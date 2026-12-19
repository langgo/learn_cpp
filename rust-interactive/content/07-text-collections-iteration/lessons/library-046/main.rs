fn main() {
    let mut mapped = [1, 2, 3].into_iter().map(|value| {
        println!("convert={value}");
        value * 10
    });
    println!("created");
    let first = mapped.next();
    println!("first={first:?}");
}
