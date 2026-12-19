fn main() {
    let mut values = vec![10, 20];
    println!("missing={:?}", values.get(2));
    if let Some(value) = values.get_mut(1) {
        *value += 5;
    }
    let first = values.get(0).unwrap();
    println!("first={first}");
    values.push(30);
    println!("values={values:?}");
    let slice = values.as_mut_slice();
    slice[0] += 1;
    println!("slice={slice:?}");
    println!("updated={values:?}");
}
