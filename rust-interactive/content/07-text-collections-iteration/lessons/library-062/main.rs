fn main() {
    let mut values = [2, 4, 5, 6].into_iter();
    let valid = values.all(|value| {
        println!("test={value}");
        value % 2 == 0
    });
    println!("valid={valid}, remaining={:?}", values.next());
    println!("empty={}", std::iter::empty::<i32>().all(|value| value > 0));
}
