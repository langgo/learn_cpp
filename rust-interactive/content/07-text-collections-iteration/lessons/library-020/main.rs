fn keep_even(value: &i32) -> bool {
    println!("visit={value}");
    value % 2 == 0
}

fn main() {
    let mut values = vec![3, 2, 4, 1];
    values.retain(keep_even);
    println!("remaining={values:?}");
}
