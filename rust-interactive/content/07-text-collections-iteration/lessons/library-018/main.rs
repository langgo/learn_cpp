fn main() {
    let mut values = vec![10, 30];
    values.insert(1, 20);
    println!("insert={values:?}");
    let removed = values.remove(0);
    println!("removed={removed}, remaining={values:?}");
    values.insert(values.len(), 40);
    println!("tail={values:?}");
}
