fn main() {
    let mut values = [1, 2, 3, 4].into_iter();
    let found = values.find(|value| {
        println!("test={value}");
        *value >= 2
    });
    println!("found={found:?}");
    println!("remaining={:?}", values.next());
}
