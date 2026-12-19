fn update(value: &mut i32) -> bool {
    println!("visit={value}");
    *value += 10;
    *value >= 12
}

fn main() {
    let mut values = vec![3, 1, 4, 2];
    values.retain_mut(update);
    println!("remaining={values:?}");
}
