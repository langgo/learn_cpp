fn main() {
    let mut values = vec![10, 20, 30, 40];
    let removed = values.swap_remove(1);
    println!("removed={removed}");
    println!("remaining={values:?}");
}
