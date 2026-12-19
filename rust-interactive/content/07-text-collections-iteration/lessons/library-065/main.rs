fn main() {
    let mut values = [1, 2, 3, 4].into_iter();
    let prefix: Vec<i32> = values.by_ref().take(2).collect();
    println!("prefix={prefix:?}");
    println!("next={:?}", values.next());
    let rest: Vec<i32> = values.collect();
    println!("rest={rest:?}");
}
