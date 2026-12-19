fn main() {
    let mut values = vec![7];
    let mut next = 9;
    for wanted in [3, 3, 1, 3] {
        values.resize_with(wanted, || { let value = next; next += 1; value });
        println!("values={values:?}; next={next}");
    }
}
