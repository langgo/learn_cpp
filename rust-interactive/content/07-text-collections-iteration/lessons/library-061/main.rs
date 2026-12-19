fn main() {
    let mut values = [1, 2, 3].into_iter();
    let hit = values.any(|value| {
        println!("test={value}");
        value == 2
    });
    println!("hit={hit}, remaining={:?}", values.next());
    println!("empty={}", std::iter::empty::<i32>().any(|value| value > 0));
}
