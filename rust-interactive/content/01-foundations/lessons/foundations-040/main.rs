fn main() {
    let mut count = 5i32;
    println!("before={count}");
    let outcome = count += 3;
    println!("after={count} outcome={outcome:?}");
}
